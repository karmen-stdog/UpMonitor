#ifndef AXISHISWIDGET_H
#define AXISHISWIDGET_H

#include <QObject>
#include <QWidget>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "ui/pages/querypage/pagerwidget.h"
#include "axishistable.h"
#include "dao/axisdao.h"
#include "core/his.h"

class AxisHisWidget : public QWidget
{
    Q_OBJECT
public:
    explicit AxisHisWidget(QWidget *parent = nullptr);

private slots:
    void onQueryClicked();
    void onPageChanged(int page);

private:
    void reload();

    QDateTimeEdit *m_beginEdit;
    QDateTimeEdit *m_endEdit;
    QComboBox *m_deviceCombo;
    QPushButton *m_queryBtn;
    AxisHisTable *m_table;
    PagerWidget *m_pager;

    AxisDao m_dao;
    int m_page;
};

#endif // AXISHISWIDGET_H
