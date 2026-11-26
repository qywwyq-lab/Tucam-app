#ifndef QTDECORATEBOOLPROPERTYMANAGER_H
#define QTDECORATEBOOLPROPERTYMANAGER_H

#include "qteditorfactory.h"
#include "qttreepropertybrowser.h"
#include "qtvariantproperty.h"
#include "qtpropertybrowser.h"

class TUStringPropertyManager : public QtStringPropertyManager
{
    Q_OBJECT
public:
    explicit TUStringPropertyManager(QObject *parent = 0);
    ~TUStringPropertyManager();

public Q_SLOTS:

Q_SIGNALS:

protected:
    QString valueText(const QtProperty *property) const;
    virtual void initializeProperty(QtProperty *property);
    virtual void uninitializeProperty(QtProperty *property);
private:
    struct Data {
        QString prefix;
        QString suffix;
    };
    QMap<const QtProperty *, Data> propertyToData;
};

#endif // QTDECORATEBOOLPROPERTYMANAGER_H
