#include "commandproperty.h"
#include <QBoxLayout>

CommandProperty::CommandProperty(QObject *parent)
    : QtAbstractEditorFactory<CommandPropertyManager>(parent)
{
    originalFactory = new QtLineEditFactory(this);
    m_manager = NULL;
    m_property= NULL;
    m_Text    = "Execute";
}

CommandProperty::~CommandProperty()
{
    // not need to delete editors because they will be deleted by originalFactory in its destructor
}

void CommandProperty::setText(QString text)
{
    m_Text = text;
}

void CommandProperty::connectPropertyManager(CommandPropertyManager *manager)
{
    originalFactory->addPropertyManager(manager);
}

QWidget *CommandProperty::createEditor(CommandPropertyManager *manager, QtProperty *property,
        QWidget *parent)
{
    QtAbstractEditorFactoryBase *base = originalFactory;
    QWidget *w = base->createEditor(property, parent);
    if (!w)
        return 0;

    QWidget* groupEditor = new QWidget();
    QPushButton* button = new QPushButton(groupEditor);
    groupEditor->setParent(parent);
    QHBoxLayout *layout = new QHBoxLayout(groupEditor);
    groupEditor->setLayout(layout);
    layout->setContentsMargins(0, 0, 0, 0);
    button->setText(m_Text);
    layout->addWidget(button);
    connect(button, SIGNAL(clicked()), this, SLOT(on_button_clicked()));
    m_manager = manager;
    m_property= property;

    return groupEditor;
}

void CommandProperty::disconnectPropertyManager(CommandPropertyManager *manager)
{
    originalFactory->removePropertyManager(manager);
}

void CommandProperty::on_button_clicked()
{
    if(NULL == m_manager || NULL == m_property)
        return;

    emit(valueChanged(m_property, m_property->propertyName()));

    return;
}
