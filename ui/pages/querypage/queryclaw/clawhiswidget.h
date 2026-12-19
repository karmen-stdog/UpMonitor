#ifndef CLAWHISWIDGET_H
#define CLAWHISWIDGET_H

#include <QObject>
#include <QWidget>
#include "clawhistable.h"
#include "ui/pages/querypage/pagerwidget.h"
#include <QComboBox>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "core/his.h"
#include "dao/clawdao.h"

class ClawHisWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ClawHisWidget(QWidget *parent = nullptr);

signals:

private slots:
    void onQueryClicked();
    void onPageChanged(int page);

private:
    void reload();
    QDateTimeEdit *m_beginEdit;
    QDateTimeEdit *m_endEdit;
    QComboBox     *m_deviceCombo;
    QPushButton   *m_queryBtn;
    ClawHisTable *m_table;
    PagerWidget   *m_pager;

    ClawDao m_dao;
    int m_page;

};

#endif // CLAWHISWIDGET_H
