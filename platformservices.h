#ifndef PLATFORMSERVICES_H
#define PLATFORMSERVICES_H
#include <QObject>
#include <QString>
class QSystemTrayIcon;class QMenu;
class PlatformServices:public QObject{Q_OBJECT
public:explicit PlatformServices(QObject *parent=nullptr);static QString platformName();static QString runtimeInfo();static QString pathReport();static QString encodingReport();static QString hotkeyHint();void initTray();bool trayAvailable()const;void notify(const QString &title,const QString &text);
signals:void showRequested();void quitRequested();void logLine(const QString &line);
private:bool notifyViaDBus(const QString &,const QString &);QSystemTrayIcon *m_tray=nullptr;QMenu *m_menu=nullptr;
};
#endif
