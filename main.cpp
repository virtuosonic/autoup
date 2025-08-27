
#include <QCoreApplication>
#include <QString>
#include <QDebug>

#include "updater.h"

void noUpdateAvailable()
{
	qDebug() << "No update available.";
	QCoreApplication::exit(0);
}

void errorOccurred(const QString &errorString)
{
	qWarning() << errorString;
	QCoreApplication::exit(1);
}

int main(int argc, char *argv[]) {
	QCoreApplication app(argc, argv);

	try{
		// Pass path to local config.json (can be in same dir)
		QString configPath {"config.json"};
		if (argc > 1)
		{
			// allow custom path via CLI
			configPath = argv[1];
		}
		virtuosonic::Updater updater(configPath);
		QObject::connect(&updater, &virtuosonic::Updater::noUpdateAvailable, &noUpdateAvailable);
		QObject::connect(&updater, &virtuosonic::Updater::errorOccurred, &errorOccurred);
		QObject::connect(&updater, &virtuosonic::Updater::updateAvailable, [&](const QString &newVersion){
			qDebug() << "new version available:" << newVersion;
			updater.runInstaller();
			QCoreApplication::exit(0);
		});
		return app.exec();
	}
	catch(std::exception &e)
	{
		qWarning() << "Failed to initialize updater." << e.what();
		return 1;
	}
}

