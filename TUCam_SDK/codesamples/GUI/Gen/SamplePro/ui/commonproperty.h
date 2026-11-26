#ifndef COMMONPROPERTY_H
#define COMMONPROPERTY_H

#include <QWidget>
#include <QMap>
#include <QBoxLayout>
#include <QLabel>
#include "camerainterfacemanager.h"

namespace Ui {
class CommonProperty;
}

typedef QMap<QString, QWidget*>   TSMAPCOMMON;

class CommonProperty : public QWidget
{
    Q_OBJECT

public:
    explicit CommonProperty(QWidget *parent = nullptr);
    ~CommonProperty();

    void InitUI();
    void UpdateUI();
    void SetConnect(const bool connect) { isConnect = connect; }

private slots:
   void slotPressed();
   void slotClicked(bool value);
   void slotEditFinish();
   void slotEditDoubleFinish();
   void slotIndexChanged(int value);

private:
    Ui::CommonProperty *ui;

    bool isConnect;
    TSMAPCOMMON commonMap;
    QString  GetName(QWidget* widget);

    QWidget* HBoxLayoutUI(QLabel *label, QWidget *uiWidget);

    QWidget* GetCommandUI(TUCAM_ELEMENT &node);
    QWidget* GetBoolUI(TUCAM_ELEMENT &node);
    QWidget* GetIntUI(TUCAM_ELEMENT &node);
    QWidget* GetFloatUI(TUCAM_ELEMENT &node);
    QWidget* GetEnumUI(TUCAM_ELEMENT &node);
    QWidget* GetStringUI(TUCAM_ELEMENT &node);
};

#endif // COMMONPROPERTY_H
