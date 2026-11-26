#include "TUStringPropertyManager.h"

TUStringPropertyManager::TUStringPropertyManager(QObject *parent)
    : QtStringPropertyManager(parent)
{
}

TUStringPropertyManager::~TUStringPropertyManager()
{

}

QString TUStringPropertyManager::valueText(const QtProperty *property) const
{
    QString text = QtStringPropertyManager::valueText(property);
    if (!propertyToData.contains(property))
        return text;

    TUStringPropertyManager::Data data = propertyToData[property];
    text = data.prefix + text + data.suffix;

    return text;
}

void TUStringPropertyManager::initializeProperty(QtProperty *property)
{
    propertyToData[property] = TUStringPropertyManager::Data();
    QtStringPropertyManager::initializeProperty(property);
}

void TUStringPropertyManager::uninitializeProperty(QtProperty *property)
{
    propertyToData.remove(property);
    QtStringPropertyManager::uninitializeProperty(property);
}
