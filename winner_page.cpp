#include "winner_page.h"
#include "ui_winner_page.h"

winner_page::winner_page(QDialog *parent)
    : QDialog(parent)
    , ui(new Ui::winner_page)
{
    ui->setupUi(this);
}

winner_page::~winner_page()
{
    delete ui;
}

void winner_page::on_restart_button_clicked()
{
    this->accept();
}

void winner_page::set_winner(int color){
    if(color == 1){
        ui->label_2->setText(QString("CheckMate!"));
        ui->label->setText(QString("White is winner!"));
    }
    else if(color == 0){
        ui->label_2->setText(QString("CheckMate!"));
        ui->label->setText(QString("Black is winner!"));
    }
    //스테일메이트
    else{
        ui->label_2->setText(QString("StaleMate!"));
        ui->label->setText(QString("Draw the game"));
    }
}

void winner_page::timeOut_winner(bool color){
    ui->label_2->setText(QString("Time Out!"));

    if(color == 1){
        ui->label->setText(QString("White is winner!"));
    }
    else{
        ui->label->setText(QString("Black is winner!"));
    }
}


