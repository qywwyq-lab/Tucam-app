#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "globalsubjectapi.h"
#include "cameradrawframe.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public TSObserver
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void slotInit(bool isCamOpen);
    void slotSetTitleBarHint(QString str);

private:
    Ui::MainWindow *ui;
    int GetActualSize(int size);
    CameraDrawFrame *cameraDrawFrame;
};
#endif // MAINWINDOW_H
