#ifndef SETTINGCARDWIDGET_H
#define SETTINGCARDWIDGET_H

#include <QFrame>
#include <QVBoxLayout>
#include <QString>
#include <QLabel>

class SettingCardWidget : public QFrame
{
    Q_OBJECT
public:
    explicit SettingCardWidget(const QString &title, QWidget *parent = nullptr);
    void addField(const QString &field, QWidget *editor);


signals:

public slots:

private:
    QVBoxLayout *m_fields = nullptr;
};

#endif // SETTINGCARDWIDGET_H
