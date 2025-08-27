#include "updater.h"

#include <QNetworkReply>
#include <QNetworkRequest>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QDebug>
#include <exception>
#include <format>

using namespace std;

Updater::Updater(const QString &configPath, QObject *parent)
	: QObject(parent), m_manager(new QNetworkAccessManager(this))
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
	m_updateUrl = QUrl(configObj["updateUrl"].toString());

	if (m_currentVersion.isEmpty() || !m_updateUrl.isValid()) {
		qWarning() << "Missing fields in config.json";
		exit(1);
		return;
	}

	qDebug() << "Current version:" << m_currentVersion;
	qDebug() << "Fetching update info from:" << m_updateUrl;

	connect(m_manager, &QNetworkAccessManager::finished, this, &Updater::onReply);
	m_manager->get(QNetworkRequest(m_updateUrl));
}

void Updater::onReply(QNetworkReply *reply) {
	if (reply->error() != QNetworkReply::NoError)
	{
		qWarning() << "Error fetching update info:" << reply->errorString();
		// @todo error signal

		return;
	}

	QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
	if (!doc.isObject())
	{
		throw(runtime_error("Invalid config JSON."));
	}

	QJsonObject obj = doc.object();
	QString latestVersion = obj["version"].toString();
	QString installerUrl = obj["installer"].toString();

	qDebug() << "Latest version:" << latestVersion;

	if (latestVersion > m_currentVersion) {
		qDebug() << "Update available, downloading installer...";

		QNetworkReply *dl = m_manager->get(QNetworkRequest(QUrl(installerUrl)));
		connect(dl, &QNetworkReply::finished, this, [=]() {
			QFile file("update_installer.exe");
			if (!file.open(QIODevice::WriteOnly)) {
				qWarning() << "Failed to save installer.";
				QCoreApplication::quit();
				return;
			}
			file.write(dl->readAll());
			file.close();
			dl->deleteLater();

			qDebug() << "Installer downloaded. Running silently...";
			QProcess::startDetached("update_installer.exe", {"/S"});
			QCoreApplication::quit();
		});
	} else {
		qDebug() << "No update required.";
		QCoreApplication::quit();
	}
}
