#ifndef COMMANDPROPERTYMANAGER_H
#define COMMANDPROPERTYMANAGER_H

#include "qteditorfactory.h"
#include "qttreepropertybrowser.h"
#include "qtvariantproperty.h"
#include "qtpropertybrowser.h"

class QT_QTPROPERTYBROWSER_EXPORT CommandPropertyManager: public QtStringPropertyManager
{
    Q_OBJECT
public:
    explicit CommandPropertyManager(QObject *parent = 0);
    ~CommandPropertyManager();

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

#endif // COMMANDPROPERTYMANAGER_H
