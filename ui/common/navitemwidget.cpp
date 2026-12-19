#include "navitemwidget.h"

NavItemWidget::NavItemWidget(const QString &iconBase, const QString &text, QWidget *parent)
    : QToolButton(parent)
{
    setObjectName("navItem");
    setText(text);
    setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    setCheckable(true);
    setIconSize(QSize(24, 24));
    setCursor(Qt::PointingHandCursor);
    setFixedHeight(76);

    QIcon icon;
    icon.addFile(iconBase + QStringLiteral(".svg"), QSize(24, 24), QIcon::Normal, QIcon::Off);
    icon.addFile(iconBase + QStringLiteral("_on.svg"), QSize(24, 24), QIcon::Normal, QIcon::On);
    setIcon(icon);
}
