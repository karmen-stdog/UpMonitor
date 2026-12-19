#ifndef CAMERAHISWIDGET_H
#define CAMERAHISWIDGET_H

#include <QObject>
#include <QWidget>
#include "camerahistable.h"
#include "ui/pages/querypage/pagerwidget.h"
#include <QComboBox>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "core/his.h"
#include "dao/cameradao.h"

class CameraHisWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CameraHisWidget(QWidget *parent = nullptr);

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
    CameraHisTable *m_table;
    PagerWidget   *m_pager;

    CameraDao m_dao;
    int m_page;
};

#endif // CAMERAHISWIDGET_H
