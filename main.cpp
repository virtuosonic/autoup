
#include <QCoreApplication>
#include <QString>
#include <QDebug>

#include "updater.h"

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
		return app.exec();
	}
	catch(std::exception &e)
	{
		qWarning() << "Failed to initialize updater." << e.what();
		return 1;
	}
}

