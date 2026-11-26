#ifndef QTDECORATEDBOOLFACTORY_H
#define QTDECORATEDBOOLFACTORY_H

#include "TUStringPropertyManager.h"
#include <QMessageBox>
#include <QPushButton>

class QT_QTPROPERTYBROWSER_EXPORT TUStringFactory : public QtAbstractEditorFactory<TUStringPropertyManager>
{
    Q_OBJECT
public:
    explicit TUStringFactory(QObject *parent = 0);
    ~TUStringFactory();

    void setText(QString text);

protected:
    void connectPropertyManager(TUStringPropertyManager *manager);
    QWidget *createEditor(TUStringPropertyManager *manager, QtProperty *property,
                QWidget *parent);
    void disconnectPropertyManager(TUStringPropertyManager *manager);

Q_SIGNALS:
    void valueChanged(QtProperty *property, const QVariant &val);

private slots:
    void on_pbtn_clicked();

private:
    /* We delegate responsibilities for QtBoolPropertyManager, which is a base class
       of DecoratedDoublePropertyManager to appropriate QtDoubleSpinBoxFactory */
    QtLineEditFactory *originalFactory;
    TUStringPropertyManager *m_manager;
    QtProperty *m_property;
    QString m_Text;
    bool m_bChange;
};

#endif // QTDECORATEDBOOLFACTORY_H
