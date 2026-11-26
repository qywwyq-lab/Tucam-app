#ifndef PANELINFORMATION_H
#define PANELINFORMATION_H

#include <QWidget>
#include "HelperCamera.h"

namespace Ui {
class CPanelInformation;
}

class CPanelInformation : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelInformation(QWidget *parent = 0);
    virtual ~CPanelInformation();

signals:
    void SignalCameraStatus(bool isOpened);

public:
    void EnablePanel();
    void UpdateValues();
    void EnumerateCameras();

    inline void SetHelperCameraPointer(CHelperCamera *helper) { m_helperCamera = helper; }

private slots:
    void on_pushButtonOpen_clicked();  //click the open button to trigger the slot function

private:
    Ui::CPanelInformation *ui;

    CHelperCamera *m_helperCamera = nullptr;
};

#endif // PANELINFORMATION_H
