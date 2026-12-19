#ifndef CLAWWIDGET_H
#define CLAWWIDGET_H

#include <QObject>
#include <QWidget>
#include "core/devicedata.h"
#include "sumcard/sumcardwidget.h"
#include <QGridLayout>

class ClawWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ClawWidget(QWidget *parent = nullptr);

signals:

public slots:

private:
    SumCardWidget *createCard(const ClawPoint &claw);
    void fillCard(SumCardWidget *card,const ClawPoint &claw);
    QGridLayout *m_grid = nullptr;
    QMap<int, SumCardWidget *> m_cards;

};

#endif // CLAWWIDGET_H
