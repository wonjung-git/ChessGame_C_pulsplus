#include "promotion_widget.h"
#include "ui_promotion_widget.h"

promotion_widget::promotion_widget(QDialog *parent)
    : QDialog(parent)
    , ui(new Ui::promotion_widget)
{
    ui->setupUi(this);
}

promotion_widget::~promotion_widget()
{
    delete ui;
}

void promotion_widget::on_QueenButton_clicked()
{
    promotion = 'q';
    this->accept();
}


void promotion_widget::on_RookButton_clicked()
{
    promotion = 'r';
    this->accept();
}


void promotion_widget::on_BishopButton_clicked()
{
    promotion = 'b';
    this->accept();
}


void promotion_widget::on_KnightButton_clicked()
{
    promotion = 'n';
    this->accept();
}

char promotion_widget::get_promotion(){
    return promotion;
}

