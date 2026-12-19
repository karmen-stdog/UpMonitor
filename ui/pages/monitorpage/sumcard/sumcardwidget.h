#ifndef SUMCARDWIDGET_H
#define SUMCARDWIDGET_H

#include <QWidget>
#include <QVector>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QVariant>
#include <QMap>
#include <QGridLayout>
#include "datamanager/datamanager.h"
#include <QProgressBar>

class SumCardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SumCardWidget(const QString &title, const QList<QString> &fields,const QList<QString> &labels,QWidget *parent = nullptr);
    void setValues(const QMap<QString, QString> &values);
    void setStylesheet(const QString &field,const QString &style);

private:
    QMap<QString,QLabel*> m_labels;
    QLabel *m_led;

signals:

public slots:
};
#endif // SUMCARDWIDGET_H
