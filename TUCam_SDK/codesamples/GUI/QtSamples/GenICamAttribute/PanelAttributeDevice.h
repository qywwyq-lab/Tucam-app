#ifndef TUPROPGRP_H
#define TUPROPGRP_H

#include <QWidget>
#include <QMap>
#include <QVBoxLayout>
#include <QMutex>
#include <QScrollArea>
#include <QTimerEvent>
#include "TUStringFactory.h"
#include "TUCamApi.h"
#include "qteditorfactory.h"
#include "qtvariantproperty.h"
#include "qttreepropertybrowser.h"

#define MAX_LINE_WIDTH  5
#define MAX_GROUP       10

//  define the minimum value of macro
#ifndef TUMIN
#define TUMIN(a, b) ((a) > (b) ? (b) : (a))
#endif

//  define the maximum value of macro
#ifndef TUMAX
#define TUMAX(a, b) ((a) >= (b) ? (a) : (b))
#endif

class MainWindow;
class QtProperty;
class QtVariantProperty;
class QtTreePropertyBrowser;

class TUStringFactory;
class TUStringPropertyManager;


typedef QMap<QtProperty *, QString> TSMAPPROPTOID;
typedef QMap<QString, QtVariantProperty *> TSMAPIDTOPROP;


class CPanelAttributeDevice : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelAttributeDevice(TUCAM_OPEN &opCam, QWidget *parent = 0);
    ~CPanelAttributeDevice();

    void SetParent(void *pParam);

    void SetopCam(TUCAM_OPEN &opCam);

    HDTUCAM getCamHandle();

    void RefreshValue();

    void InitGraphicsPropertyUI();

    void UnInitGraphicsPropertyUI();

    void startTime();

    void killTime();

    void setItemsEnabled(bool en = true);
    void OnRefreshMap(const QString name);

    void refreshElementItem(const QString &name);
    void refreshElementItemRange(const QString &name);
    void refreshElementItemEnum(const QString &idName);

    //Refresh the element items for all properties, including value ranges and current values
    void refreshPropertyAll();

    void ReconnectCamera();

    void SetOperatorMode(TU_VISIBILITY mode) { m_visbility = mode; }

    bool IsTrigger() { return m_bTrigger; }
    bool IsRam() { return m_bRam; }
    void SetSlaveItemDisable();
    void UpdateTECOperationMode();

signals:
    void sglRefreshUI(const QString&);
    void sglUpdatePropertyElemRange(CPanelAttributeDevice *pPropGrp, const QString&);
    void sglUpdatePropertyElemEnum(CPanelAttributeDevice *pPropGrp, const QString&);

private slots:
    void valueChanged(QtProperty *property, const QVariant &value);

protected:
    virtual void timerEvent(QTimerEvent *event);
    virtual void resizeEvent(QResizeEvent *event);

private:
    void AddPropertyMap(QtProperty *property, QtVariantProperty *vproperty, const QString &id);
    void OnTimeStamp(PTUCAM_ELEMENT pNode);
    void OnTrigger(PTUCAM_ELEMENT pNode);
    void PropertyEnable(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote);

    void removeAllSubProperty(QtVariantProperty *variProp);

    void removeLastSubProperty(QtVariantProperty *variProp);

    QString  IPV4IntegerToString(quint32 ip);
    quint32  IPV4StringToInteger(const QString& ip);

    QString  MACIntegerToString(quint64 mac);
    quint64  MACStringToInteger(const QString& mac);

    QString  StampIntegerToString(quint64 stamp);

    void RefreshUI();
    void SetElementPropVisiblity(TUCAM_ELEMENT note, QtVariantProperty *item);

    void changePropertyElementEnum(const QString &idName);

    TSMAPPROPTOID             m_tmptoi;
    TSMAPIDTOPROP             m_tmitop;
    TSMAPIDTOPROP             m_timeMap;
    TSMAPIDTOPROP             m_refreshMap;


    QtTreePropertyBrowser    *m_pTPBGrp;
    QtVariantEditorFactory   *m_pVEFGrp;
    QtVariantPropertyManager *m_pVPMGrp;

    TUStringFactory          *m_pCommdFactory;
    TUStringPropertyManager  *m_pCommdManager;

    bool                      m_bIsChanged;
    TUCAM_OPEN                m_opCam;
    int                       m_nTmID;
    QMutex                    *m_mutex;
    MainWindow                *m_pWin;
    double                    m_dbTemp;
    bool                      m_bTime;
    const QString m_decimalsAttribute;
    bool m_itemEnable;
    TU_VISIBILITY m_visbility;
    bool m_bTrigger;
    bool m_bRam;
    QScrollArea *scrollArea;
    bool m_isSlaveDev;
};

#endif // TUPROPGRP_H
