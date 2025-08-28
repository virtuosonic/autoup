#ifndef UPDATER_H
#define UPDATER_H

#include <QNetworkAccessManager>
#include <QRestAccessManager>

namespace virtuosonic {

class Updater : public QObject {
	Q_OBJECT
public:
	explicit Updater(const QString &configPath, QObject *parent = nullptr);
	void runInstaller();
signals:
	void updateAvailable(const QString &newVersion);
	void noUpdateAvailable();
	void errorOccurred(const QString &errorString);
private slots:
	void onReply(QRestReply &reply);


private:
	QNetworkAccessManager *m_manager;
	QRestAccessManager* m_mgr;
	QString m_currentVersion;
	QString m_installerFilename;
};

} // namespace virtuosonic

#endif // UPDATER_H
