#ifndef PANELSAVE_H
#define PANELSAVE_H

#include <QWidget>

#include "HelperCamera.h"

namespace Ui {
class PanelSave;
}

class CPanelSave : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelSave(QWidget *parent = nullptr);   // standard constructor
    ~CPanelSave();

signals:
    void SignalStartLive(bool isLive);

public:
    void EnablePanel();
    void UpdateValue();
    void UpdateParameterRange();

    void SetHelperCameraPointer(CHelperCamera *helper);

private:
    void UpdateLiveButtonText();

    void SetImageSavePath(const std::string &dir);
    void SetImageSaveName(const std::string &name);
    void SetImageSaveFrames(const int &frames);

    void UpdateData(bool bSaveAndValidate = true);

private slots:
    void on_pushButtonLive_clicked();
    void on_pushButtonSave_clicked();
    void on_pushButtonBrowse_clicked();
    void on_spinBoxFrames_valueChanged(int value);
    void on_message_saveStop();

private:
    Ui::PanelSave *ui;

private:
    int m_frames;
    std::string m_path;
    std::string m_name;

    CHelperCamera *m_helperCamera;      // camera helper object pointer
    HelperImageSavePtr m_helperSave;    // image save helper object pointer
};

#endif // PANELSAVE_H
