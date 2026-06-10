#ifndef PROMOTION_WIDGET_H
#define PROMOTION_WIDGET_H

#include <QDialog>

namespace Ui {
class promotion_widget;
}

class promotion_widget : public QDialog
{
    Q_OBJECT

public:
    explicit promotion_widget(QDialog *parent = nullptr);
    ~promotion_widget();

    char get_promotion();

private slots:
    void on_QueenButton_clicked();

    void on_RookButton_clicked();

    void on_BishopButton_clicked();

    void on_KnightButton_clicked();

private:
    Ui::promotion_widget *ui;
    char promotion = 'q';
};

#endif // PROMOTION_WIDGET_H
