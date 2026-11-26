#include "commandpropertymanager.h"

CommandPropertyManager::CommandPropertyManager(QObject *parent)
     : QtStringPropertyManager(parent)
{

}

CommandPropertyManager::~CommandPropertyManager()
{

}

QString CommandPropertyManager::valueText(const QtProperty *property) const
{
    QString text = QtStringPropertyManager::valueText(property);
    if (!propertyToData.contains(property))
        return text;

    CommandPropertyManager::Data data = propertyToData[property];
    text = data.prefix + text + data.suffix;

    return text;
}

void CommandPropertyManager::initializeProperty(QtProperty *property)
{
    propertyToData[property] = CommandPropertyManager::Data();
    QtStringPropertyManager::initializeProperty(property);
}

void CommandPropertyManager::uninitializeProperty(QtProperty *property)
{
    propertyToData.remove(property);
    QtStringPropertyManager::uninitializeProperty(property);
}
