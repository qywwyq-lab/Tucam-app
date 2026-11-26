#ifndef CAMERAPROPERTY_H
#define CAMERAPROPERTY_H

#include <QWidget>
#include <QMap>
#include <QVBoxLayout>
#include <QMutex>
#include "commandproperty.h"
#include "camerainterfacemanager.h"
#include <QThread>

namespace Ui {
class CameraProperty;
}

class QtProperty;
class QtVariantProperty;
class QtTreePropertyBrowser;

class CommandProperty;
class CommandPropertyManager;

typedef QMap<QtProperty *, QString>        TSMAPPROPTOID;
typedef QMap<QString, QtVariantProperty *> TSMAPIDTOPROP;

class CameraProperty : public QWidget
{
    Q_OBJECT

public:
    explicit CameraProperty(QWidget *parent = 0, TUXML_DEVICE xml = TU_CAMERA_XML);
    ~CameraProperty();

    void InitUI();
    void UnInitUI();
    void UpdateUI();
    void RefreshVisibility();

signals:
    void sglUpdate();

private slots:
    void sltUpdate();
    // 属性值改变
    void valueChanged(QtProperty *property, const QVariant &value);

    void slotTimeEvent();
protected:
    virtual void timerEvent(QTimerEvent *event);

private:
    Ui::CameraProperty *ui;

    void bindConnections();

    // 初始化图形绘制属性界面
    void InitGraphicsPropertyUI();

    // 反初始化图形绘制属性界面
    void UnInitGraphicsPropertyUI();

    void StartTime();

    void KillTime();

    // 添加属性映射表
    void AddPropertyMap(QtProperty *property, QtVariantProperty *vproperty, const QString &id);

    void OnRefreshMap(const QString name);
    void OnTimeEvent();
    void OnAddCommon(PTUCAM_ELEMENT pNode);
    void OnTimeStamp(PTUCAM_ELEMENT pNode);

    // 属性使能
    void PropertyEnable(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote);

    void SetPropertyTip(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote);

    void RemoveAllSubProperty(QtVariantProperty *variProp);

    void RemoveLastSubProperty(QtVariantProperty *variProp);

    QString  HEXIntegerToString(quint64 val);
    quint64  HEXStringToInteger(const QString& val);

    QString  IPV4IntegerToString(quint32 ip);
    quint32  IPV4StringToInteger(const QString& ip);

    QString  MACIntegerToString(quint64 mac);
    quint64  MACStringToInteger(const QString& mac);

    TSMAPPROPTOID             m_PropertyID;         // 属性id映射表
    TSMAPIDTOPROP             m_PropertyMap;        // id属性映射表
    TSMAPIDTOPROP             m_PropertyTime;       // id定时器
    TSMAPIDTOPROP             m_PropertyRefresh;    // id界面刷新

    QtTreePropertyBrowser    *m_pTPBGrp;            // 属性树形浏览器
    QtVariantEditorFactory   *m_pVEFGrp;            // 属性修改工厂
    QtVariantPropertyManager *m_pVPMGrp;            // 属性管理

    CommandProperty          *m_pCommand;
    CommandPropertyManager   *m_pCommandManager;

    bool                      isInit;               // 是否初始化
    bool                      isValueChanged;       // 值是否可改
    bool                      isConnect;            // 是连接
    int                       timeID;               // 定时器
    double                    currentTemperature;   // 当前温度
    QMutex                    mutexID;              // 线程锁
    QMutex                    mutexTimeID;          // 线程锁
    HDTUCAM                   hIdxTUCam;            // 相机句柄

    TUXML_DEVICE              m_Xml;

    QThread                   *m_thread;
};

#endif // CAMERAPROPERTY_H
