#include "parampage.h"

#include <QLabel>
#include <QVBoxLayout>

ParamPage::ParamPage(QWidget *parent) : QWidget(parent)
{
    setObjectName("paramPage");

    auto *label = new QLabel(QStringLiteral("参数日志页"), this);
    label->setObjectName("sectionTitle");
    label->setAlignment(Qt::AlignCenter);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(label);
}
