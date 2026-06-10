#ifndef WINNER_PAGE_H
#define WINNER_PAGE_H

#include <QDialog>

namespace Ui {
class winner_page;
}

class winner_page : public QDialog
{
    Q_OBJECT

public:
    explicit winner_page(QDialog *parent = nullptr);
    ~winner_page();

    void set_winner(int color);
    void timeOut_winner(bool color);

private slots:
    void on_restart_button_clicked();

private:
    Ui::winner_page *ui;
};

#endif // WINNER_PAGE_H
