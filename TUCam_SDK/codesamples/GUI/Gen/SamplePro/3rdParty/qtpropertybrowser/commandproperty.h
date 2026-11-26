#ifndef COMMANDPROPERTY_H
#define COMMANDPROPERTY_H

#include "commandpropertymanager.h"
#include <QPushButton>

class QT_QTPROPERTYBROWSER_EXPORT CommandProperty : public QtAbstractEditorFactory<CommandPropertyManager>
{
    Q_OBJECT
public:
    explicit CommandProperty(QObject *parent = 0);
    ~CommandProperty();

    void setText(QString text);

protected:
    void connectPropertyManager(CommandPropertyManager *manager);
    QWidget *createEditor(CommandPropertyManager *manager, QtProperty *property,
                QWidget *parent);
    void disconnectPropertyManager(CommandPropertyManager *manager);

Q_SIGNALS:
    void valueChanged(QtProperty *property, const QVariant &val);

private slots:
    void on_button_clicked();

private:
    /* We delegate responsibilities for QtBoolPropertyManager, which is a base class
       of DecoratedDoublePropertyManager to appropriate QtDoubleSpinBoxFactory */
    QtLineEditFactory *originalFactory;
    CommandPropertyManager *m_manager;
    QtProperty *m_property;
    QString m_Text;
};

#endif // COMMANDPROPERTY_H
