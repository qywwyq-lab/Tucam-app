#ifndef PANELDRAW_H
#define PANELDRAW_H

#include <QWidget>
#include "HelperCamera.h"
#include "HelperDraw.h"

namespace Ui {
class CPanelDraw;
}

class CPanelDraw : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelDraw(QWidget *parent = 0);
    ~CPanelDraw();
    void SetHelperCameraPointer(CHelperCamera *helper);

public slots:
    void SlotOpenCamera(bool isOpen = true);

private:
    Ui::CPanelDraw *ui;
    CHelperCamera *m_helperCamera = nullptr;
    CHelperDraw *m_helperDraw = nullptr;
};

#endif // PANELDRAW_H
