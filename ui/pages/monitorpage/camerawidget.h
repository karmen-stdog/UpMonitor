#ifndef CAMERAWIDGET_H
#define CAMERAWIDGET_H

#include <QObject>
#include <QWidget>
#include "sumcard/sumcardwidget.h"
#include "core/devicedata.h"

class CameraWidget : public QWidget
{
    Q_OBJECT
public:
    explicit CameraWidget(QWidget *parent = nullptr);

signals:

public slots:

private:
    SumCardWidget *createCard(const CameraPoint &camera);
    void fillCard(SumCardWidget *card, const CameraPoint &camera);
    QGridLayout *m_grid = nullptr;
    QMap<int, SumCardWidget *> m_cards;
};

#endif // CAMERAWIDGET_H
