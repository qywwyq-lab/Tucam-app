#ifndef CPanelAttributeStream_H
#define CPanelAttributeStream_H


#include "qteditorfactory.h"
#include "qtvariantproperty.h"
#include "qttreepropertybrowser.h"

#include <QWidget>
#include <QMap>
#include <QVBoxLayout>
#include <QMutex>
#include <QTimerEvent>
#include "TUStringFactory.h"
#include "TUCamApi.h"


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


class CPanelAttributeStream : public QWidget
{
    Q_OBJECT

public:
    explicit CPanelAttributeStream(TUCAM_OPEN &opCam, QWidget *parent = 0);
    ~CPanelAttributeStream();

    void SetParent(void *pParam);

    void SetopCam(TUCAM_OPEN &opCam);

    void RefreshValue();

    void InitGraphicsPropertyUI();

    void UnInitGraphicsPropertyUI();

    void refreshPropertyAll();

    void ReconnectCamera();

    void startTime();

    void killTime();
    void SetSlaveItemDisable();

private slots:
    void valueChanged(QtProperty *property, const QVariant &value);

protected:
    virtual void timerEvent(QTimerEvent *event);

private:
    void AddPropertyMap(QtProperty *property, QtVariantProperty *vproperty, const QString &id);

    void OnRefreshMap(const QString name);

    void PropertyEnable(QtVariantProperty *vproperty, PTUCAM_ELEMENT pNote);

    void removeAllSubProperty(QtVariantProperty *variProp);

    void removeLastSubProperty(QtVariantProperty *variProp);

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
    bool                       m_bTime;
    bool m_isSlaveDev;
};

#endif // CPanelAttributeStream_H
