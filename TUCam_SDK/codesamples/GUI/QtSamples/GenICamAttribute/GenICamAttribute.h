#ifndef GENICAMATTRIBUTE_H
#define GENICAMATTRIBUTE_H

#include <QWidget>
#include "HelperCamera.h"
#include "PanelAttributeDevice.h"
#include "PanelAttributeStream.h"

namespace Ui {
class CGenICamAttribute;
}

class CGenICamAttribute : public QWidget
{
    Q_OBJECT

public:
    explicit CGenICamAttribute(QWidget *parent = 0);
    ~CGenICamAttribute();

protected:
    virtual void timerEvent(QTimerEvent* event);

private:
    void InitAttributeWidget();
    void UpdateTitle();

private slots:
    void SlotStartLive(bool isLive);

    void on_comboBoxVisibility_currentIndexChanged(int index);

    void on_tabWidget_currentChanged(int index);

private:
    Ui::CGenICamAttribute *ui;

private:
    int m_updateFrameRateTimerId;
    QString m_title;
    int m_cameraCount = 0;    //camera amount
    QString m_curExePath;        //path of the current exe file
    CHelperCamera m_helperCamera;
    CPanelAttributeDevice *m_panelAttributeDevice = nullptr;
    CPanelAttributeStream *m_panelAttributeStream = nullptr;
};

#endif // GENICAMATTRIBUTE_H
