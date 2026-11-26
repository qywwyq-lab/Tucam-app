#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "cameramanager.h"
#include "genicaminteface.h"
#include "imagecapture.h"
#include "imageadjustment.h"
#include "imagecoloradjustment.h"
#include <QScreen>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    showMaximized();
    cameraDrawFrame = NULL;
    GlobalAttachObserver(this);
    connect(CameraManager::GetInstance(), SIGNAL(signalInit(bool)), this, SLOT(slotInit(bool)));
    connect(CameraManager::GetInstance(), SIGNAL(signalSetTitleBarHint(QString)), this, SLOT(slotSetTitleBarHint(QString)));
    CameraManager::GetInstance()->InitCamera();
    qDebug("MainWindow::MainWindow");
}

MainWindow::~MainWindow()
{
    qDebug("MainWindow::~MainWindow()");
    CameraManager::GetInstance()->CloseCamera();
    GlobalDetachObserver(this);
    delete ui;
}

//ch:初始化软件界面 | en:Initial GUI
void MainWindow::slotInit(bool isCamOpen)
{
    if (!isCamOpen)
    {
        return;
    }

    if (NULL != cameraDrawFrame)
    {
        CameraManager::GetInstance()->Notify(MESSAGE_CAMERA_CONNECT, 0);
        return;
    }
    //ch:相机控制界面 | en:Camera control ui
    QWidget *leftWidget = new QWidget(this);
    ui->scrollArea->setWidget(leftWidget);
    QVBoxLayout *vBoxLayout = new QVBoxLayout(leftWidget);
    vBoxLayout->setContentsMargins(0, 0, 0, 0);
    vBoxLayout->addWidget(new ImageCapture(this));
    vBoxLayout->addWidget(new GenicamInteface(this));
    vBoxLayout->addWidget(new ImageAdjustment(this));
    vBoxLayout->addWidget(new ImageColorAdjustment(this));

    QSpacerItem *item = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    vBoxLayout->addSpacerItem(item);
#ifdef Q_OS_LINUX
    ui->scrollArea->setFixedWidth(GetActualSize(500));
#else
    ui->scrollArea->setFixedWidth(GetActualSize(350));
#endif
    ui->scrollArea->setObjectName("leftFrame");
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    //ch:相机预览界面 | en:Camera preview ui
    QWidget *drawWidget = new QWidget(this);
    ui->horizontalLayout->insertWidget(1, drawWidget);
    QGridLayout *gridLayout = new QGridLayout(drawWidget);
    cameraDrawFrame = new CameraDrawFrame(this);
    gridLayout->addWidget(cameraDrawFrame, 0, 0, 1, 1);
}

//ch:相机开启状态 | en:Camera open status
void MainWindow::slotSetTitleBarHint(QString str)
{
    QString title = "SamplePro: " + str;
    setWindowTitle(title);
}

//ch:自适应屏幕参数 | en:Adaptive screen parameters
int MainWindow::GetActualSize(int size)
{
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenRect = screen->availableGeometry();
    int width = screenRect.width() + screenRect.x();
    if (width < 1920)
    {
        return size;
    }
    return width * size / 1920.0;
}
