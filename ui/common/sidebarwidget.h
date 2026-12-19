#ifndef SIDEBARWIDGET_H
#define SIDEBARWIDGET_H

#include <QWidget>
#include "navitemwidget.h"
#include <QButtonGroup>
#include <QVBoxLayout>


class QButtonGroup;

class SideBarWidget : public QWidget
{
    Q_OBJECT
public:
    explicit SideBarWidget(QWidget *parent = nullptr);

    void addNavItem(const QString &iconPath, const QString &text);
    void setCurrentIndex(int index);

signals:
    void pageTurned(int index);

private:
    QButtonGroup *m_group = nullptr;
};

#endif // SIDEBARWIDGET_H
