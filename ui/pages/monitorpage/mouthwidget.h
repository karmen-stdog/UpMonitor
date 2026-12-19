#ifndef MOUTHWIDGET_H
#define MOUTHWIDGET_H

#include <QObject>
#include <QWidget>
#include "core/devicedata.h"
#include "sumcard/sumcardwidget.h"
#include <QGridLayout>

class MouthWidget : public QWidget
{
    Q_OBJECT
public:
    explicit MouthWidget(QWidget *parent = nullptr);

signals:

public slots:

private:
    SumCardWidget *createCard(const MouthPoint &mouth);
    void fillCard(SumCardWidget *card,const MouthPoint &mouth);
    QGridLayout *m_grid = nullptr;
    QMap<int, SumCardWidget *> m_cards;

};

#endif // MOUTHWIDGET_H
