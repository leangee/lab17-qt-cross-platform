#include "mainwindow.h"
#include "platformservices.h"
#include <QLabel>
#include <QTextEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCloseEvent>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QTextStream>
#include <QMessageBox>
#include <QShortcut>
#include <QKeySequence>
#include <QList>
MainWindow::MainWindow(PlatformServices *services,QWidget *p):QWidget(p),m_services(services){setWindowTitle("PlatformDemo — кроссплатформенность");resize(820,620);auto *root=new QVBoxLayout(this);m_card=new QLabel(this);m_card->setWordWrap(true);root->addWidget(m_card);auto *buttons=new QHBoxLayout;auto *paths=new QPushButton("Пути",this);auto *encoding=new QPushButton("Кодировки",this);auto *notification=new QPushButton("Уведомление",this);auto *tray=new QPushButton("Скрыть в трей",this);auto *hotkeys=new QPushButton("Горячие клавиши",this);for(auto *b:{paths,encoding,notification,tray,hotkeys})buttons->addWidget(b);root->addLayout(buttons);m_trayOnClose=new QCheckBox("Сворачивать в трей при закрытии окна",this);m_trayOnClose->setChecked(true);root->addWidget(m_trayOnClose);m_output=new QTextEdit(this);m_output->setReadOnly(true);root->addWidget(m_output,1);
 connect(paths,&QPushButton::clicked,this,&MainWindow::showPaths);connect(encoding,&QPushButton::clicked,this,&MainWindow::showEncoding);connect(notification,&QPushButton::clicked,this,&MainWindow::notify);connect(tray,&QPushButton::clicked,this,&MainWindow::hideToTray);connect(hotkeys,&QPushButton::clicked,this,&MainWindow::showHotkeys);
 connect(m_services,&PlatformServices::showRequested,this,[this]{show();raise();activateWindow();report("Окно восстановлено");});connect(m_services,&PlatformServices::quitRequested,this,[this]{m_forceQuit=true;close();});connect(m_services,&PlatformServices::logLine,this,&MainWindow::report);
 m_card->setText(QStringLiteral("Платформа: %1\n%2\n%3").arg(PlatformServices::platformName(),PlatformServices::runtimeInfo(),PlatformServices::hotkeyHint()));report("Приложение готово");
 auto *save=new QShortcut(QKeySequence(QKeySequence::Save),this);connect(save,&QShortcut::activated,this,&MainWindow::saveReport);auto *help=new QShortcut(QKeySequence(Qt::Key_F1),this);connect(help,&QShortcut::activated,this,&MainWindow::showHotkeys);
}
void MainWindow::report(const QString &s){m_output->append(s);}
void MainWindow::showPaths(){report("--- Пути ---");report(PlatformServices::pathReport());}
void MainWindow::showEncoding(){report("--- Кодировки ---");report(PlatformServices::encodingReport());}
void MainWindow::notify(){m_services->notify("PlatformDemo","Проверочное уведомление на "+PlatformServices::platformName());}
void MainWindow::hideToTray(){if(!m_services->trayAvailable()){QMessageBox::information(this,"Трей","Системный трей недоступен в этой сессии.");report("Сворачивание отменено: трей недоступен");return;}hide();m_services->notify("PlatformDemo","Приложение свёрнуто в трей");}
void MainWindow::showHotkeys(){QFile f(":/text/hotkeys.txt");QString s;if(f.open(QIODevice::ReadOnly|QIODevice::Text))s=QString::fromUtf8(f.readAll());else s="Справка недоступна";QMessageBox::information(this,"Горячие клавиши",s+"\n"+PlatformServices::hotkeyHint());}
void MainWindow::saveReport(){const QString dir=QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);QDir().mkpath(dir);const QString path=QDir(dir).filePath("platform-report.txt");QFile f(path);if(!f.open(QIODevice::WriteOnly|QIODevice::Text|QIODevice::Truncate)){report("Не удалось сохранить отчёт: "+f.errorString());return;}f.write(m_output->toPlainText().toUtf8());report("Отчёт сохранён: "+path);}
void MainWindow::closeEvent(QCloseEvent *e){if(!m_forceQuit&&m_trayOnClose->isChecked()&&m_services->trayAvailable()){hide();m_services->notify("PlatformDemo","Приложение осталось в системном трее");e->ignore();return;}e->accept();}
