#include "alarmpage.h"

#include <QLabel>
#include <QVBoxLayout>

AlarmPage::AlarmPage(QWidget *parent) : QWidget(parent)
{
    setObjectName("alarmPage");

    auto *label = new QLabel(QStringLiteral("报警日志页"), this);
    label->setObjectName("sectionTitle");
    label->setAlignment(Qt::AlignCenter);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(label);
}
