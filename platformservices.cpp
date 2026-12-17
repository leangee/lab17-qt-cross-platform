#include "platformservices.h"
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QKeySequence>
#include <QLocale>
#include <QNetworkInterface>
#include <QSysInfo>
#include <QStringList>
#include <QVariantMap>
#include <QStandardPaths>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QIcon>
#include <QDebug>
#ifdef USE_DBUS_NOTIFICATIONS
#include <QDBusConnection>
#include <QDBusMessage>
#endif
PlatformServices::PlatformServices(QObject *p):QObject(p){}
QString PlatformServices::platformName(){
#if defined(Q_OS_WIN)
 return "Windows";
#elif defined(Q_OS_MACOS)
 return "macOS";
#elif defined(Q_OS_LINUX)
 return "Linux";
#else
 return "Other";
#endif
}
QString PlatformServices::runtimeInfo(){return QStringLiteral("ОС: %1\nQt: %2\nАрхитектура: %3").arg(QSysInfo::prettyProductName(),qVersion(),QSysInfo::currentCpuArchitecture());}
QString PlatformServices::pathReport(){QStringList out;out<<"Разделитель пути: "<<QDir::separator();out<<"Домашний каталог: "<<QDir::homePath();out<<"Данные приложения: "<<QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);out<<"Настройки: "<<QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);out<<"Документы: "<<QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);out<<"Временные файлы: "<<QStandardPaths::writableLocation(QStandardPaths::TempLocation);return out.join('\n');}
QString PlatformServices::encodingReport(){const QString sample=QStringLiteral("Проверка кодировки: ёж, номер 5");const QByteArray utf8=sample.toUtf8();const QByteArray local=sample.toLocal8Bit();return QStringLiteral("Исходная строка: %1\nРазмер UTF-8: %2 байт\nРазмер local 8-bit: %3 байт\nЧтение UTF-8: %4\nСистемная локаль: %5").arg(sample).arg(utf8.size()).arg(local.size()).arg(QString::fromUtf8(utf8)).arg(QLocale::system().name());}
QString PlatformServices::hotkeyHint(){return QStringLiteral("Сохранить: %1 | Выход: %2").arg(QKeySequence(QKeySequence::Save).toString(QKeySequence::NativeText),QKeySequence(QKeySequence::Quit).toString(QKeySequence::NativeText));}
void PlatformServices::initTray(){if(!QSystemTrayIcon::isSystemTrayAvailable()){emit logLine("Системный трей недоступен; будет использован запасной способ");return;}m_tray=new QSystemTrayIcon(QIcon::fromTheme("applications-office"),this);m_menu=new QMenu;auto *show=m_menu->addAction("Показать окно");auto *note=m_menu->addAction("Проверить уведомление");auto *quit=m_menu->addAction("Выход");connect(show,&QAction::triggered,this,&PlatformServices::showRequested);connect(note,&QAction::triggered,this,[this]{notify("PlatformDemo","Проверочное уведомление");});connect(quit,&QAction::triggered,this,&PlatformServices::quitRequested);connect(m_tray,&QSystemTrayIcon::activated,this,[this](QSystemTrayIcon::ActivationReason reason){if(reason==QSystemTrayIcon::Trigger||reason==QSystemTrayIcon::DoubleClick)emit showRequested();});m_tray->setContextMenu(m_menu);m_tray->show();emit logLine("Системный трей доступен");}
bool PlatformServices::trayAvailable()const{return m_tray&&m_tray->isVisible();}
void PlatformServices::notify(const QString &title,const QString &text){
#ifdef Q_OS_WIN
 if(m_tray){m_tray->showMessage(title,text,QSystemTrayIcon::Information,4000);emit logLine("Уведомление отправлено через трей");return;}
#elif defined(Q_OS_LINUX)
 if(notifyViaDBus(title,text)){emit logLine("Уведомление отправлено через DBus");return;}
#endif
 qInfo().noquote()<<"[УВЕДОМЛЕНИЕ]"<<title<<text;emit logLine("Нет системной службы уведомлений; сообщение записано в журнал");
}
bool PlatformServices::notifyViaDBus(const QString &title,const QString &text){
#ifdef USE_DBUS_NOTIFICATIONS
 QDBusMessage msg=QDBusMessage::createMethodCall("org.freedesktop.Notifications","/org/freedesktop/Notifications","org.freedesktop.Notifications","Notify");QVariantList args;args<<"PlatformDemo"<<0u<<QString()<<title<<text<<QStringList()<<QVariantMap()<<-1;msg.setArguments(args);const auto reply=QDBusConnection::sessionBus().call(msg);if(reply.type()==QDBusMessage::ErrorMessage){emit logLine("DBus: "+reply.errorMessage());return false;}return true;
#else
 Q_UNUSED(title) Q_UNUSED(text) return false;
#endif
}
