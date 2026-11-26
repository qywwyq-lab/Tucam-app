#include "TUStringFactory.h"
#include <QBoxLayout>

TUStringFactory::TUStringFactory(QObject *parent)
    : QtAbstractEditorFactory<TUStringPropertyManager>(parent)
{
    originalFactory = new QtLineEditFactory(this);
    m_manager = NULL;
    m_property= NULL;
    m_bChange = false;
    m_Text    = "PushButton";
}

TUStringFactory::~TUStringFactory()
{
    // not need to delete editors because they will be deleted by originalFactory in its destructor
}

void TUStringFactory::setText(QString text)
{
    m_Text = text;
}

void TUStringFactory::connectPropertyManager(TUStringPropertyManager *manager)
{
    originalFactory->addPropertyManager(manager);
}

QWidget *TUStringFactory::createEditor(TUStringPropertyManager *manager, QtProperty *property,
        QWidget *parent)
{
    QtAbstractEditorFactoryBase *base = originalFactory;
    QWidget *w = base->createEditor(property, parent);
    if (!w)
        return 0;

    QWidget* groupEditor = new QWidget();
    QPushButton* btn = new QPushButton(groupEditor);
    groupEditor->setParent(parent);
    QHBoxLayout *layout = new QHBoxLayout(groupEditor);
    groupEditor->setLayout(layout);
    layout->setContentsMargins(0, 0, 0, 0);
    btn->setText(m_Text);
    layout->addWidget(btn);
    connect(btn, SIGNAL(clicked()), this, SLOT(on_pbtn_clicked()));
    m_manager = manager;
    m_property= property;

    return groupEditor;
}

void TUStringFactory::disconnectPropertyManager(TUStringPropertyManager *manager)
{
    originalFactory->removePropertyManager(manager);
}

void TUStringFactory::on_pbtn_clicked()
{
    if(NULL == m_manager || NULL == m_property)
        return;

    //QString str = m_manager->value(m_property);
    emit(valueChanged(m_property, m_property->propertyName()));

    return;
}
