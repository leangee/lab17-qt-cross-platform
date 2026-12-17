#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QWidget>
class QLabel;class QTextEdit;class QCheckBox;class PlatformServices;class QCloseEvent;
class MainWindow:public QWidget{Q_OBJECT
public:explicit MainWindow(PlatformServices *services,QWidget *parent=nullptr);
protected:void closeEvent(QCloseEvent *event)override;
private slots:void showPaths();void showEncoding();void notify();void hideToTray();void saveReport();void showHotkeys();
private:void report(const QString &line);PlatformServices *m_services=nullptr;QLabel *m_card=nullptr;QTextEdit *m_output=nullptr;QCheckBox *m_trayOnClose=nullptr;bool m_forceQuit=false;
};
#endif
