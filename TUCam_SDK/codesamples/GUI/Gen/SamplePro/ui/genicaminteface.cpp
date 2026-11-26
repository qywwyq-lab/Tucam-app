#include "genicaminteface.h"
#include "ui_genicaminteface.h"
#include "camerainterfacemanager.h"
#include "genicammanager.h"
#include "previewmanager.h"
#include "globalsubjectapi.h"
#include <QThread>
#include "fpscalculatemanager.h"
#include "framecountcalculatemanager.h"
#include "cameramanager.h"

GenicamInteface::GenicamInteface(QWidget *parent) :
    QFrame(parent),
    ui(new Ui::GenicamInteface)
{
    ui->setupUi(this);

    bindConnections();

    m_cameraGroup = NULL;
    m_cameralinkGroup= NULL;
    m_commonGrop = NULL;
    isConnect    = true;
    isPreview    = false;
    timeConnect  = 0;
    tabWidgetGenicam = new QTabWidget(this);
    ((QVBoxLayout *)ui->gridGroupBox->layout())->addWidget(tabWidgetGenicam);
    tabWidgetGenicam->setFixedHeight(450);
    tabWidgetGenicam->hide();

    GlobalAttachObserver(this);

    InitUI();
}

GenicamInteface::~GenicamInteface()
{
    KillConnectTime();

    //TUCAM_DELOBJ(m_cameraGroup);
    TUCAM_DELOBJ(m_commonGrop);
    TUCAM_DELOBJ(m_cameralinkGroup);
    GlobalDetachObserver(this);

    qDebug("GenicamInteface::~GenicamInteface()");
    delete ui;
}

void GenicamInteface::sltUpdate()
{
    if(NULL != m_cameraGroup)
    {
        m_cameraGroup->UpdateUI();
    }
    if(NULL != m_commonGrop)
    {
        m_commonGrop->UpdateUI();
    }
    if(NULL != m_cameralinkGroup)
    {
        m_cameralinkGroup->UpdateUI();
    }
    UpdateUI();
}

void GenicamInteface::sltUpdateCount(uint count)
{
    QString szCnt;
    szCnt.sprintf("Counter :%u", count);
    ui->labelFrameCount->setText(szCnt);
}

void GenicamInteface::sltUpdateFps(float fps)
{
    QString szFps;
    szFps.sprintf("FPS :%.2f fps", fps);
    ui->labelFrameFps->setText(szFps);
}

void GenicamInteface::slotCameraStatus(int status)
{
    if (0 != status)
    {
        qDebug("Camera Disconnect");
        isPreview = PreviewManager::GetInstance()->IsPreview();
        isConnect = false;
        CameraManager::GetInstance()->Notify(MESSAGE_CAMERA_DISCONNECT, 0);
        ui->pushButtonPreview->setEnabled(isConnect);

        if(NULL != m_cameraGroup)
        {
            m_cameraGroup->UnInitUI();
        }

        if(NULL != m_commonGrop)
        {
            m_commonGrop->SetConnect(false);
        }

        if (isPreview)
        {
            PreviewManager::GetInstance()->StopPreview();
            CameraManager::GetInstance()->Notify(MESSAGE_PREVIEW_UPDATE, 0);
        }

        CameraManager::GetInstance()->CloseCamera();
        CameraManager::GetInstance()->InitCamera();
    }
}
//ch:绑定链接 | en:Bind connections
void GenicamInteface::bindConnections()
{
    connect(this, SIGNAL(sglUpdateCount(uint)), this, SLOT(sltUpdateCount(uint)));
    connect(FpsCalculateManager::GetInstance(), SIGNAL(sglUpdateFps(float)), this, SLOT(sltUpdateFps(float)));
}

//ch:初始化相机控制调节界面 | en:Initialize the camera control ui
void GenicamInteface::InitUI()
{
    ui->gridGroupBox->setVisible(true);

    ui->comboBoxCamera->blockSignals(true);
    ui->comboBoxCamera->clear();
    int count  = CameraInterfaceManager::GetInstance()->GetCameraCount();
    for (int i = 0; i < count; ++i)
    {
        ui->comboBoxCamera->addItem(CameraInterfaceManager::GetInstance()->GetCameraName(i));
    }
    ui->comboBoxCamera->blockSignals(false);

    InitTabUI();

    StartConnectTime();
}

void GenicamInteface::InitTabUI()
{
    if(NULL == m_cameraGroup && IsSupport())
    {
        m_cameraGroup = new CameraProperty(tabWidgetGenicam);
    }

    if(NULL == m_commonGrop && IsSupport())
    {
        m_commonGrop  = new CommonProperty(tabWidgetGenicam);
    }

    if(NULL == m_cameralinkGroup && CameraInterfaceManager::GetInstance()->IsSupportGenicamCameralink())
    {
        m_cameralinkGroup = new CameraProperty(tabWidgetGenicam, TU_CAMERALINK_XML);
    }

    int tabIndex = 0;
    tabWidgetGenicam->clear();
    if(NULL != m_cameraGroup)
    {
        tabIndex = 0;
        tabWidgetGenicam->insertTab(tabIndex, m_cameraGroup, tr("Device Properties"));
        m_cameraGroup->InitUI();
        connect(this, SIGNAL(sglCameraStatus(int)), this, SLOT(slotCameraStatus(int)));
    }

    if(NULL != m_commonGrop)
    {
        ++tabIndex;
        tabWidgetGenicam->insertTab(tabIndex, m_commonGrop, tr("Common Properties"));
        m_commonGrop->InitUI();
    }

    if(NULL != m_cameralinkGroup)
    {
        ++tabIndex;
        tabWidgetGenicam->insertTab(tabIndex, m_cameralinkGroup, tr("Stream Properties"));
        m_cameralinkGroup->InitUI();
    }
    tabWidgetGenicam->setVisible(false);
    ui->checkBoxVisibility->setVisible(CameraInterfaceManager::GetInstance()->IsSupportVisibility());
    ui->comboBoxVisibility->setVisible(CameraInterfaceManager::GetInstance()->IsSupportVisibility());
    ui->comboBoxVisibility->blockSignals(true);
    ui->comboBoxVisibility->clear();
    ui->comboBoxVisibility->addItems(GenicamManager::GetInstance()->GetVisibilityList());
    ui->comboBoxVisibility->setCurrentIndex(0);
    ui->comboBoxVisibility->blockSignals(false);

    ui->checkBoxCallBack->setVisible(CameraInterfaceManager::GetInstance()->IsSupportCallBackRawImage());
    PreviewManager::GetInstance()->SetCallBackDraw(CameraInterfaceManager::GetInstance()->IsSupportCallBackRawImage());

    UpdateUI();
}

//ch:更新相机控制调节界面 | en:Update the camera control ui
void GenicamInteface::UpdateUI()
{
    if (PreviewManager::GetInstance()->IsPreview())
    {
        ui->pushButtonPreview->setText(tr("Stop"));
    }
    else
    {
        ui->pushButtonPreview->setText(tr("Live"));
    }
    ui->pushButtonPreview->setChecked(PreviewManager::GetInstance()->IsPreview());
    ui->labelCamera->setEnabled(!PreviewManager::GetInstance()->IsPreview());
    ui->comboBoxCamera->setEnabled(!PreviewManager::GetInstance()->IsPreview());
    ui->checkBoxPreview->setEnabled(PreviewManager::GetInstance()->IsPreview());

    ui->spinBoxBufferNumber->blockSignals(true);
    ui->spinBoxBufferNumber->setValue(CameraInterfaceManager::GetInstance()->GetTriggerBufFrames());
    ui->spinBoxBufferNumber->blockSignals(false);
    ui->spinBoxBufferNumber->setEnabled(!PreviewManager::GetInstance()->IsPreview());
    ui->labelBuffers->setEnabled(!PreviewManager::GetInstance()->IsPreview());
    ui->checkBoxPreview->setChecked(PreviewManager::GetInstance()->IsDraw());

    if (!IsSupport())
        return;

    ui->comboBoxVisibility->blockSignals(true);
    ui->comboBoxVisibility->setCurrentIndex(CameraInterfaceManager::GetInstance()->GetVisibility());
    ui->comboBoxVisibility->blockSignals(false);

    ui->comboBoxVisibility->setEnabled(GenicamManager::GetInstance()->GetVisibilityCheck());
    ui->checkBoxVisibility->setChecked(GenicamManager::GetInstance()->GetVisibilityCheck());
    ui->checkBoxCallBack->setChecked(PreviewManager::GetInstance()->IsCallBackDraw());
    tabWidgetGenicam->setVisible(GenicamManager::GetInstance()->GetVisibilityCheck());
}

void GenicamInteface::RefreshUI()
{
    TUCAM_DELOBJ(m_cameraGroup);
    TUCAM_DELOBJ(m_commonGrop);
    TUCAM_DELOBJ(m_cameralinkGroup);
    InitTabUI();
}

void GenicamInteface::ConnectCamera()
{
    if(NULL != m_cameraGroup)
    {
        isConnect = true;
        m_cameraGroup->InitUI();
    }

    if(NULL != m_commonGrop)
    {
        m_commonGrop->SetConnect(true);
        m_commonGrop->UpdateUI();
    }
    ui->pushButtonPreview->setEnabled(isConnect);
    StartConnectTime();
    if (isPreview)
    {
        PreviewManager::GetInstance()->StartPreview();
        CameraManager::GetInstance()->Notify(MESSAGE_PREVIEW_UPDATE, 0);
    }
}

//ch:观察相应的状态刷新 | en:Observer the status refresh
void GenicamInteface::UpdateObserver(int message, void *param)
{
    switch (message)
    {
    case MESSAGE_GENICAM_CONTROL:
    case MESSAGE_PREVIEW_UPDATE:
        sltUpdate();
        break;
    case MESSAGE_UPDATE_UI:
        RefreshUI();
        break;
    case MESSAGE_CAMERA_CONNECT:
        ConnectCamera();
        break;
    default:
        break;
    }
}

void GenicamInteface::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == timeConnect)
    {
        int status = CameraInterfaceManager::GetInstance()->GetConnectStatus();
        if (0 != status)
        {
            emit sglCameraStatus(status);
            KillConnectTime();
        }

        uint frameCount = FrameCountCalculateManager::GetInstance()->GetFrameCount();
        emit sglUpdateCount(frameCount);
    }
}

void GenicamInteface::StartConnectTime()
{
    if (0 != timeConnect)
        return;

    timeConnect = startTimer(100);
}

void GenicamInteface::KillConnectTime()
{
    if (0 == timeConnect)
        return;

    killTimer(timeConnect);
    timeConnect = 0;
}
//ch:是否支持Genicam相机 | en:Whether the genicam camera is supported
bool GenicamInteface::IsSupport()
{
    if (!isConnect)
    {
        return false;
    }

    if (!CameraInterfaceManager::GetInstance()->IsSupportGenicamCamera())
    {
        return false;
    }
    return true;
}

//ch:相机功能可见性选择 | en:Camera feature visibility selection
void GenicamInteface::on_comboBoxVisibility_currentIndexChanged(int index)
{
    CameraInterfaceManager::GetInstance()->SetVisibility(index);

    if(NULL != m_cameraGroup)
    {
        m_cameraGroup->RefreshVisibility();
    }

    if(NULL != m_cameralinkGroup)
    {
        m_cameralinkGroup->RefreshVisibility();
    }

    UpdateUI();
}

//ch:相机功能是否可见 | en:Whether camera functions are visible
void GenicamInteface::on_checkBoxVisibility_clicked(bool checked)
{
    GenicamManager::GetInstance()->SetVisibilityCheck(checked);
    UpdateUI();
}

//ch:相机是否预览 | en:Whether camera preview
void GenicamInteface::on_pushButtonPreview_clicked(bool checked)
{
    if (!isConnect)
    {
        return;
    }

    if (checked)
    {
        PreviewManager::GetInstance()->StartPreview();
    }
    else
    {
        PreviewManager::GetInstance()->StopPreview();
    }

    CameraManager::GetInstance()->Notify(MESSAGE_PREVIEW_UPDATE, 0);
}

//ch:相机切换 | en:Camera index changed
void GenicamInteface::on_comboBoxCamera_currentIndexChanged(int index)
{
    CameraInterfaceManager::GetInstance()->SetCurrentCamera(index);
    CameraManager::GetInstance()->Notify(MESSAGE_UPDATE_UI, 0);
    CameraManager::GetInstance()->signalFinishCameraInit();
}

//ch:相机是否预览显示 | en：Is Preview
void GenicamInteface::on_checkBoxPreview_clicked(bool checked)
{
    PreviewManager::GetInstance()->SetDraw(checked);
    CameraManager::GetInstance()->Notify(MESSAGE_PREVIEW_UPDATE, 0);
}

//ch:帧缓存张数设置 | en：Set frame buffers number
void GenicamInteface::on_spinBoxBufferNumber_valueChanged(int arg1)
{
    CameraInterfaceManager::GetInstance()->SetTriggerBufFrames(arg1);
    UpdateUI();
}

//ch:相机CallBack预览显示 | en：CallBack Preview
void GenicamInteface::on_checkBoxCallBack_clicked(bool checked)
{
    PreviewManager::GetInstance()->SetCallBackDraw(checked);
    UpdateUI();
}
