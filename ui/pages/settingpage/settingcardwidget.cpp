#include "settingcardwidget.h"

SettingCardWidget::SettingCardWidget(const QString &title, QWidget *parent)
    : QFrame (parent)
{
    setObjectName("settingCard");
    auto *titleLabel = new QLabel(title);
    titleLabel->setObjectName("settingTitle");

    m_fields = new QVBoxLayout();
    m_fields->setSpacing(5);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(28,28,28,28);
    layout->addWidget(titleLabel);
    layout->setSpacing(20);
    layout->addLayout(m_fields);
    layout->addStretch();
}

void SettingCardWidget::addField(const QString &field, QWidget *editor)
{
    auto *label = new QLabel(field);
    label->setObjectName("fieldTitle");

    m_fields->addWidget(label);
    m_fields->addWidget(editor);
    m_fields->addSpacing(20);
}
