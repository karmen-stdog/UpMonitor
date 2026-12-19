#ifndef MOUTHHISWIDGET_H
#define MOUTHHISWIDGET_H

#include <QObject>
#include <QWidget>
#include "mouthhistable.h"
#include "ui/pages/querypage/pagerwidget.h"
#include <QComboBox>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "dao/mouthdao.h"
#include "core/his.h"

class MouthHisWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MouthHisWidget(QWidget *parent = nullptr);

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
    MouthHisTable *m_table;
    PagerWidget   *m_pager;

    MouthDao m_dao;
    int m_page;
};

#endif // MOUTHHISWIDGET_H
