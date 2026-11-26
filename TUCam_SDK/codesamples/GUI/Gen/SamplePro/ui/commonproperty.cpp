#include "commonproperty.h"
#include "ui_commonproperty.h"
#include "genicammanager.h"
#include <QScrollArea>
#include <QPushButton>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>

CommonProperty::CommonProperty(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::CommonProperty)
{
    ui->setupUi(this);
    this->setLayout(ui->verticalLayout);
    commonMap.clear();
    isConnect = false;
}

CommonProperty::~CommonProperty()
{
    delete ui;
}

// ch:初始化相机常用功能参数 | en:Initializes the common function parameters of the camera
void CommonProperty::InitUI()
{
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    QWidget *scrollContent = new QWidget(scrollArea);
    QVBoxLayout *vBoxLayout = new QVBoxLayout(scrollContent);

    char nodeName[100] = {0};
    TUCAM_ELEMENT node;
    QStringList nameList =  GenicamManager::GetInstance()->GetCommonNameList();
    for (int i = 0; i < nameList.size(); ++i)
    {
        node.pDisplayName = nodeName;
        strcpy(node.pDisplayName, nameList[i].toLocal8Bit().data());

        if (TUCAMRET_SUCCESS != CameraInterfaceManager::GetInstance()->GetGenicamElementAttr(&node))
            continue;

        switch (node.Type)
        {
        case TU_ElemBoolean:
            vBoxLayout->addWidget(GetBoolUI(node));
            break;

        case TU_ElemInteger:
            vBoxLayout->addWidget(GetIntUI(node));
            break;

        case TU_ElemFloat:
            vBoxLayout->addWidget(GetFloatUI(node));
            break;

        case TU_ElemString:
            vBoxLayout->addWidget(GetStringUI(node));
            break;

        case TU_ElemEnumeration:
            vBoxLayout->addWidget(GetEnumUI(node));
            break;

        case TU_ElemCommand:
            vBoxLayout->addWidget(GetCommandUI(node));
            break;
        default: break;
        }
    }

    QSpacerItem *item = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);
    vBoxLayout->addSpacerItem(item);
    scrollArea->setWidget(scrollContent);
    ui->verticalLayout->addWidget(scrollArea);
    isConnect = true;
}

// ch:刷新相机常用功能参数 | en:Updated the common function parameters of the camera
void CommonProperty::UpdateUI()
{
    if (!isConnect)
        return;

    char nodeName[100] = {0};
    TUCAM_ELEMENT node;
    TSMAPCOMMON::iterator it;
    for (it = commonMap.begin(); it != commonMap.end(); it++)
    {
        node.pDisplayName = nodeName;
        strcpy(node.pDisplayName, it.key().toLocal8Bit().data());
        ///qDebug("name = %s", it.key().toLocal8Bit().data());
        if (TUCAMRET_SUCCESS != CameraInterfaceManager::GetInstance()->GetGenicamElementAttr(&node))
            continue;

        it.value()->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
        switch (node.Type)
        {
        case TU_ElemBoolean:
        {
            QCheckBox* check = (QCheckBox*)it.value();
            check->blockSignals(true);
            check->setChecked(node.nVal);
            check->blockSignals(false);
        }
            break;

        case TU_ElemInteger:
        {
            QSpinBox* spin = (QSpinBox*)it.value();
            spin->blockSignals(true);
            spin->setRange(INT_MIN, INT_MAX);
            spin->setSingleStep(node.nStep);
            spin->setValue(node.nVal);
            spin->blockSignals(false);
        }
            break;

        case TU_ElemFloat:
        {
            QDoubleSpinBox* doubleSpin = (QDoubleSpinBox*)it.value();
            doubleSpin->blockSignals(true);
            doubleSpin->setRange(INT_MIN, INT_MAX);
            doubleSpin->setSingleStep(node.dbStep);
            doubleSpin->setValue(node.dbVal);
            doubleSpin->setDecimals(node.DisplayPrecision);
            doubleSpin->blockSignals(false);
        }
            break;

        case TU_ElemString:
            break;

        case TU_ElemEnumeration:
        {
            QStringList list;
            QComboBox *combo = (QComboBox*)it.value();
            list.clear();
            combo->blockSignals(true);
            combo->clear();
            for (int j = 0; j <= node.nMax; ++j)
            {
                list.append(*(node.pEntries + j));
            }
            combo->addItems(list);
            combo->setCurrentIndex(node.nVal);
            combo->blockSignals(false);
        }
            break;

        default: break;
        }
    }
}

// ch:按钮功能 | en:Button function
void CommonProperty::slotPressed()
{
    if (!isConnect)
        return;

    QPushButton *button = qobject_cast<QPushButton *>(sender());
    QString name = GetName(button);
    GenicamManager::GetInstance()->SetCurrentValue(0, name);
}

// ch:勾选功能 | en:Click function
void CommonProperty::slotClicked(bool value)
{
    if (!isConnect)
        return;

    QCheckBox *check = qobject_cast<QCheckBox *>(sender());
    QString name = GetName(check);
    GenicamManager::GetInstance()->SetCurrentValue((int)value, name);
    GenicamManager::GetInstance()->UpdateUI();
}

// ch:整型功能 | en:Integer function
void CommonProperty::slotEditFinish()
{
    if (!isConnect)
        return;

    QSpinBox *spin = qobject_cast<QSpinBox *>(sender());
    QString name = GetName(spin);
    GenicamManager::GetInstance()->SetCurrentValue(spin->value(), name);
    GenicamManager::GetInstance()->UpdateUI();
}

// ch:浮点型功能 | en:Double function
void CommonProperty::slotEditDoubleFinish()
{
    if (!isConnect)
        return;

    QDoubleSpinBox *spin = qobject_cast<QDoubleSpinBox *>(sender());
    QString name = GetName(spin);
    GenicamManager::GetInstance()->SetCurrentdbValue(spin->value(), name);
    GenicamManager::GetInstance()->UpdateUI();
}

// ch:枚举列表功能 | en:Enumerating list function
void CommonProperty::slotIndexChanged(int value)
{
    if (!isConnect)
        return;

    QComboBox *comb = qobject_cast<QComboBox *>(sender());
    QString name = GetName(comb);
    GenicamManager::GetInstance()->SetCurrentValue(value, name);
    GenicamManager::GetInstance()->UpdateUI();
}

// ch:获取控制名称 | en:Get control name
QString  CommonProperty::GetName(QWidget* widget)
{
    QString name;
    TSMAPCOMMON::iterator it;
    for (it = commonMap.begin(); it != commonMap.end(); it++)
    {
        if(widget == it.value())
        {
            name = it.key();
            break;
        }
    }
    return name;
}

// ch:水平布局界面 | en:HBoxLayout
QWidget* CommonProperty::HBoxLayoutUI(QLabel *label, QWidget *uiWidget)
{
    QWidget *widget = new QWidget();
    QHBoxLayout *horizontalLayout = new QHBoxLayout(widget);
    horizontalLayout->setContentsMargins(0, 0, 0, 0);
    horizontalLayout->addWidget(label);
    horizontalLayout->addWidget(uiWidget);
    return widget;
}

// ch:命令界面 | en:Command UI
QWidget* CommonProperty::GetCommandUI(TUCAM_ELEMENT &node)
{
    QLabel *label = new QLabel(node.pDisplayName);
    QPushButton *button = new QPushButton(node.pDisplayName);
    QWidget *widget = HBoxLayoutUI(label, button);
    commonMap[node.pDisplayName] = button;
    connect(button, SIGNAL(pressed()), this, SLOT(slotPressed()));
    button->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
    return widget;
}

// ch:勾选界面 | en:CheckBox UI
QWidget* CommonProperty::GetBoolUI(TUCAM_ELEMENT &node)
{
    QLabel *label = new QLabel(node.pDisplayName);
    QCheckBox *check = new QCheckBox(node.pDisplayName);
    QWidget *widget = HBoxLayoutUI(label, check);
    check->setChecked(node.nVal);
    commonMap[node.pDisplayName] = check;
    connect(check, SIGNAL(clicked(bool)), this, SLOT(slotClicked(bool)));
    check->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
    return widget;
}

// ch:整型界面 | en:Integer UI
QWidget* CommonProperty::GetIntUI(TUCAM_ELEMENT &node)
{
    QLabel *label = new QLabel(node.pDisplayName);
    QSpinBox *spin = new QSpinBox();
    QWidget *widget = HBoxLayoutUI(label, spin);
    spin->setRange(INT_MIN, INT_MAX);
    spin->setSingleStep(node.nStep);
    spin->setValue(node.nVal);
    commonMap[node.pDisplayName] = spin;
    connect(spin, SIGNAL(editingFinished()), this, SLOT(slotEditFinish()));
    spin->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
    return widget;
}

// ch:浮点型界面 | en:Float UI
QWidget* CommonProperty::GetFloatUI(TUCAM_ELEMENT &node)
{
    QLabel *label = new QLabel(node.pDisplayName);
    QDoubleSpinBox *doubleSpin = new QDoubleSpinBox();
    QWidget *widget = HBoxLayoutUI(label, doubleSpin);
    doubleSpin->setRange(INT_MIN, INT_MAX);
    doubleSpin->setSingleStep(node.dbStep);
    doubleSpin->setValue(node.dbVal);
    doubleSpin->setDecimals(node.DisplayPrecision);
    commonMap[node.pDisplayName] = doubleSpin;
    connect(doubleSpin, SIGNAL(editingFinished()), this, SLOT(slotEditDoubleFinish()));
    doubleSpin->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
    return widget;
}

// ch:枚举类型界面 | en:Enumerate UI
QWidget* CommonProperty::GetEnumUI(TUCAM_ELEMENT &node)
{
    QStringList list;
    QLabel *label = new QLabel(node.pDisplayName);
    QComboBox *combo = new QComboBox(0);
    QWidget *widget = HBoxLayoutUI(label, combo);
    list.clear();
    for (int j = 0; j <= node.nMax; ++j)
    {
        list.append(*(node.pEntries + j));
    }
    combo->addItems(list);
    combo->setCurrentIndex(node.nVal);
    commonMap[node.pDisplayName] = combo;
    connect(combo, SIGNAL(currentIndexChanged(int)), this, SLOT(slotIndexChanged(int)));
    combo->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
    return widget;
}

// ch:字符串界面 | en:String UI
QWidget* CommonProperty::GetStringUI(TUCAM_ELEMENT &node)
{
    QLabel *label = new QLabel(node.pDisplayName);
    QLabel *text = new QLabel(node.pDisplayName);
    QWidget *widget = HBoxLayoutUI(label, text);
    commonMap[node.pDisplayName] = text;
    text->setEnabled(TU_AM_WO == node.Access || TU_AM_RW == node.Access);
    return widget;
}
