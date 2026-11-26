#ifndef GENICAMMANAGER_H
#define GENICAMMANAGER_H

#include <QList>
#include "camerainterfacemanager.h"

class GenicamManager
{
public:
    static GenicamManager *GetInstance();
    void SetConfigPath(const QString &path) { configPath = path; }
    void SetDefault();

    bool IsSupportTDI();
    void SetVisibilityCheck(bool value);
    bool GetVisibilityCheck() {return visibilityEnable; }

    QStringList GetVisibilityList() {return visibilityList; }
    QStringList GetEnumNameList(QString name);

    void ClearCommonNameList() {commonNameList.clear(); };
    void SetCommonNameList(QString name);
    QStringList GetCommonNameList() {return commonNameList; }

    void SetCurrentValue(int value, QString name);
    void SetCurrentdbValue(double value, QString name);
    bool GetNodeEnable(QString name);
    int GetCurrentValue(QString name);
    double GetCurrentdbValue(QString name);
    void UpdateUI();
    void ResetUI();
    void UpdateDepth();
    void UpdateLevelsRange();

    void LimitBufferHeight();
    void LimitHeight(TUCAM_ELEMENT &node);

private:
    GenicamManager();
    static GenicamManager *instance;

    bool visibilityEnable;
    QString configPath;
    QStringList visibilityList;
    QStringList commonNameList;

    void Init();

    bool GetEnumList(QStringList &enumList, QString name);
    bool GetNode(TUCAM_ELEMENT &node, QString name, TUXML_DEVICE Xml = TU_CAMERA_XML);
    void SetNode(TUCAM_ELEMENT &node, QString name, TUXML_DEVICE Xml = TU_CAMERA_XML);
    int  GetMaxHeight();
};

#endif // GENICAMMANAGER_H
