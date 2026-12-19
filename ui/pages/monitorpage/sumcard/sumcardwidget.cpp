#include "sumcardwidget.h"
#include <QLayout>
#include <QDebug>
#include <QLabel>

SumCardWidget::SumCardWidget(const QString &title,const QList<QString> &fields,const QList<QString> &labels,QWidget *parent)
    : QWidget(parent)
{
    setObjectName("summaryCard");
    setAttribute(Qt::WA_StyledBackground, true);

    m_led = new QLabel(this);
    m_led->setObjectName("ledLabel");
    m_led->setFixedSize(16,16);
    auto *hlayout = new QHBoxLayout();
    auto *titleLabel = new QLabel(title, this);
    titleLabel->setObjectName("cardTitle");
    hlayout->addWidget(m_led);
    hlayout->addWidget(titleLabel);
    hlayout->addStretch();
    hlayout->setAlignment(Qt::AlignVCenter);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(hlayout,0);
    auto *content = new QWidget(this);
    layout->addWidget(content, 1);
    auto *grid = new QGridLayout(content);

    for(int i = 0; i<fields.size();i++){
        const QString field = fields[i];
        const QString label = labels[i];
        auto *label1 = new QLabel(label);
        auto *label2 = new QLabel();

        label2->setObjectName("cardValue");

        m_labels.insert(field,label2);
        int row = i/2;
        int col = i%2;
        grid->addWidget(label1,row,col*2);
        grid->addWidget(label2,row,col*2+1);
    }
}

void SumCardWidget::setValues(const QMap<QString, QString> &values)
{
    for(const auto &field:values.keys()){
        QLabel *label = m_labels.value(field);
        label->setText(values.value(field));
        if(field == "fault"){
            label->setStyleSheet(values.value(field).toInt() != 0 ? "color:red;" : QString());
        }
    }
    if(values["fault"].toInt()>0){
        m_led->setStyleSheet("background-color: red");
    }
    else {
        m_led->setStyleSheet("background-color: green");
    }
}

void SumCardWidget::setStylesheet(const QString &field, const QString &style)
{
    QLabel *label = m_labels[field];
    label->setStyleSheet(style);
}
