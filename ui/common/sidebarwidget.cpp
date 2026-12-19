#include "sidebarwidget.h"

SideBarWidget::SideBarWidget(QWidget *parent) : QWidget(parent)
{
    setObjectName("sideBar");
    setAttribute(Qt::WA_StyledBackground, true);
//    setFixedWidth(86);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 12, 0, 12);
    layout->setSpacing(2);
    m_group = new QButtonGroup(this);
    m_group->setExclusive(true);

    addNavItem(QStringLiteral(":/resource/icon/monitor"), QStringLiteral("系统监控"));
    addNavItem(QStringLiteral(":/resource/icon/param"), QStringLiteral("参数日志"));
    addNavItem(QStringLiteral(":/resource/icon/alarm"), QStringLiteral("报警日志"));
    addNavItem(QStringLiteral(":/resource/icon/query"), QStringLiteral("数据查询"));
    addNavItem(QStringLiteral(":/resource/icon/setting"), QStringLiteral("系统设置"));

    layout->addStretch();
}

void SideBarWidget::addNavItem(const QString &iconPath, const QString &text)
{
    const int index = m_group->buttons().size();
    auto *item = new NavItemWidget(iconPath, text, this);
    m_group->addButton(item, index);
    static_cast<QVBoxLayout *>(layout())->insertWidget(index, item);
    item->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    connect(item, &QToolButton::clicked, this, [this, index]{
        emit pageTurned(index);
    });

    if (index == 0) {
        item->setChecked(true);
    }
}

void SideBarWidget::setCurrentIndex(int index)
{
    QAbstractButton *button = m_group->button(index);
    if (button && !button->isChecked()) {
        button->setChecked(true);
    }
}
