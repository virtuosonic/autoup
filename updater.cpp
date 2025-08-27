#include "updater.h"

//qt
#include <QCoreApplication>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QDebug>

//std
#include <exception>
#include <format>
#include <filesystem>

using namespace std;

namespace virtuosonic {

Updater::Updater(const QString &configPath, QObject *parent) :
	QObject(parent),
	m_manager(new QNetworkAccessManager(this))
{
	// Load local config (current version + updateUrl)
	QFile configFile(configPath);
	if (!configFile.open(QIODevice::ReadOnly))
	{
		throw(runtime_error(format("Could not open config file: {}", configPath.toStdString())));
	}

	QJsonDocument configDoc = QJsonDocument::fromJson(configFile.readAll());
	configFile.close();

	if (!configDoc.isObject())
	{
		throw(runtime_error("Invalid config JSON."));
	}

	QJsonObject configObj = configDoc.object();
	m_currentVersion = configObj["version"].toString();
	auto updateUrl = QUrl(configObj["updateUrl"].toString());

	if (m_currentVersion.isEmpty() || !updateUrl.isValid()) {
		qWarning() << "Missing fields in config.json";
		exit(1);
		return;
	}

	qDebug() << "Current version:" << m_currentVersion;
	qDebug() << "Fetching update info from:" << updateUrl;

	connect(m_manager, &QNetworkAccessManager::finished, this, &Updater::onReply);
	m_manager->get(QNetworkRequest(updateUrl));
}

void Updater::runInstaller()
{
	QProcess::startDetached(m_installerFilename, {"/S"});
}

void Updater::onReply(QNetworkReply *reply) {
	if (reply->error() != QNetworkReply::NoError)
	{
		qWarning() << "Error fetching update info:" << reply->errorString();
		emit errorOccurred("Error fetching update info: " + reply->errorString());
		return;
	}

	QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
	if (!doc.isObject())
	{
		emit errorOccurred("Invalid update.json");
		return;
	}

	QJsonObject obj = doc.object();
	QString latestVersion = obj["version"].toString();
	QString installerUrl = obj["installer"].toString();

	qDebug() << "Latest version:" << latestVersion;

	if (latestVersion > m_currentVersion)
	{
		qDebug() << "Update available, downloading installer...";

		QNetworkReply *dl = m_manager->get(QNetworkRequest(QUrl(installerUrl)));
		connect(dl, &QNetworkReply::finished, this, [=]() {
			//save to temporary directory
			const auto filename = filesystem::temp_directory_path() / "update_installer.exe";
			QFile file(filename);
			if (!file.open(QIODevice::WriteOnly)) {
				qWarning() << "Failed to save installer.";
				emit errorOccurred("Failed to save installer.");
				return;
			}
			file.write(dl->readAll());
			file.close();
			dl->deleteLater();

			qDebug() << "Installer downloaded. Running silently...";
			m_installerFilename = QString::fromStdString(filename.string());
			emit updateAvailable(latestVersion);
		});
	}
	else
	{
		qDebug() << "No update required.";
		emit noUpdateAvailable();
	}
}

} // namespace virtuosonic
