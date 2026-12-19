#ifndef SETTINGPAGE_H
#define SETTINGPAGE_H

#include <QWidget>
#include "settingcardwidget.h"
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include "core/configmanager.h"

class SettingPage : public QWidget
{
    Q_OBJECT
public:
    explicit SettingPage(QWidget *parent = nullptr);

private:
    void init();
    void onLoadClicked();
    void onSaveClicked();

private:
    SettingCardWidget *m_plcCard;
    QLineEdit *m_ipEdit;
    QSpinBox *m_portSpin;
    QSpinBox *m_slaveSpin;
    QSpinBox *m_collectSpin;

    SettingCardWidget *m_uiCard;
    QSpinBox *m_summarySpin;
    QSpinBox *m_tableSpin;
    QSpinBox *m_detailSpin;

    SettingCardWidget *m_dataCard;
    QSpinBox *m_cacheSpin;

    QPushButton *m_loadBtn;
    QPushButton *m_saveBtn;
};

#endif // SETTINGPAGE_H
