#ifndef PANELSAVE_H
#define PANELSAVE_H

#include <QWidget>
#include "HelperQueue.h"
#include "HelperCamera.h"
#include "HelperStreamSave.h"

namespace Ui {
class CPanelSave;
}

class CPanelSave : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelSave(QWidget *parent = 0);
    ~CPanelSave();

    void ResetFps();
    double GetGrabingFrameRate();

    void EnablePanel();
    void UpdateValue();
    void UpdateSaveFormat();

    void SetHelperCameraPointer(CHelperCamera *helper);

    static void OnCallbackRawData(void *contex);

private:
    void SetImageSavePath(const QString &dir);
    void SetImageSaveName(const QString &name);
    void SetImageSaveFrames(const int &frames);
    void SetImageSaveStacks(const int &stacks);
    void SetImageSaveFormat(const int &format);

    void StopSaving();
    void StartSaving();
    void SetBufferNumbers(const int &frames);

    void CopyFrame(DataBlock *block, PTUCAM_RAWIMG_HEADER src);
    bool FlipVertically(PTUCAM_FRAME dst, PTUCAM_RAWIMG_HEADER src, const int &widthStep);

    void UpdateData(bool bSaveAndValidate = TRUE);

private slots:
    void on_pushButtonSave_clicked();

    void on_pushButtonGetDir_clicked();

    void on_comboBoxFormat_currentIndexChanged(int index);

    void on_lineEditName_editingFinished();

    void on_spinBoxFrames_valueChanged(int arg1);

    void on_spinBoxStacks_valueChanged(int arg1);

    void on_spinBoxBuffers_valueChanged(int arg1);

    void on_message_saveStop();

private:
    Ui::CPanelSave *ui;

private:
    int m_frames = 1;
    int m_stacks = 1;
    int m_buffers = 0;
    int m_numUnderrun = 0;

    QString m_path = "";
    QString m_name = "";

    CHelperFps m_helperFps;             // the fps helper object
    CHelperQueue m_helperQueue;         // the frame data buffer queue object
    CHelperCamera *m_helperCamera = nullptr;      // camera helper object pointer
    HelperStreamSavePtr m_helperSave = nullptr;    // image save helper object pointer
};

#endif // PANELSAVE_H
