#ifndef TOPBARWIDGET_H
#define TOPBARWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>

class QLabel;

class TopBarWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TopBarWidget(QWidget *parent = nullptr);

    void setTitle(const QString &text);

private:
    void refreshAlarm();
    QLabel *m_titleLabel = nullptr;
    QLabel *m_alarmLabel = nullptr;

signals:

public slots:
};

#endif // TOPBARWIDGET_H
