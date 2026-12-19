#ifndef PAGERWIDGET_H
#define PAGERWIDGET_H

#include <QObject>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>

class PagerWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PagerWidget(QWidget *parent = nullptr);
    void setTotal(int total, int pageSize);
    int page() const;

signals:
    void pageChanged(int page);

public slots:

private:
    int pageCount() const;
    void applyPage(int page);
    void updateUi();

    QLabel *m_totalLabel;
    QLabel *m_pageLabel;
    QPushButton *m_firstBtn;
    QPushButton *m_prevBtn;
    QPushButton *m_nextBtn;
    QPushButton *m_lastBtn;

    int m_total = 0;
    int m_pageSize;
    int m_page = 1;
};

#endif // PAGERWIDGET_H
