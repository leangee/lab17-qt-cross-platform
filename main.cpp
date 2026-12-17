#include "mainwindow.h"
#include "platformservices.h"
#include <QApplication>
#include <QCoreApplication>
int main(int argc,char *argv[]){QApplication app(argc,argv);QCoreApplication::setOrganizationName("QtLabs");QCoreApplication::setApplicationName("PlatformDemo");QCoreApplication::setApplicationVersion("1.0.0");PlatformServices services;MainWindow window(&services);window.show();services.initTray();return app.exec();}
