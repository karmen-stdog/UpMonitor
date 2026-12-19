#ifndef NAVITEMWIDGET_H
#define NAVITEMWIDGET_H

#include <QToolButton>
#include <QIcon>

class NavItemWidget : public QToolButton
{
    Q_OBJECT
public:
    explicit NavItemWidget(const QString &iconBase, const QString &text, QWidget *parent = nullptr);
};

#endif // NAVITEMWIDGET_H
