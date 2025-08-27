#ifndef UPDATER_H
#define UPDATER_H

#include <QNetworkAccessManager>

namespace virtuosonic {

class Updater : public QObject {
	Q_OBJECT
public:
	explicit Updater(const QString &configPath, QObject *parent = nullptr);

private slots:
	void onReply(QNetworkReply *reply);

private:
	QNetworkAccessManager *m_manager;
	QString m_currentVersion;
};

} // namespace virtuosonic

#endif // UPDATER_H
