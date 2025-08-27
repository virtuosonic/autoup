
#include <QCoreApplication>
#include <QString>
#include <QDebug>

#include "updater.h"

int main(int argc, char *argv[]) {
	QCoreApplication app(argc, argv);

	// Pass path to local config.json (can be in same dir)
	QString configPath = "config.json";
	if (argc > 1) {
		configPath = argv[1]; // allow custom path via CLI
	}
	try{
		Updater updater(configPath);
	}
	catch(...){
		qWarning() << "Failed to initialize updater.";
		return 1;
	}

	return app.exec();
}

#include "main.moc"
