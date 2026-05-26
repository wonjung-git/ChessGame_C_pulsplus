#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "piece.h"
#include "board.h"
#include "gamemanager.h"
#include "QElapsedTimer"
#include <vector>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->stackedWidget->setCurrentIndex(0);

    //보드 판 연결
    char col[8] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    char row[8] = {'8', '7', '6', '5', '4', '3', '2', '1'};

    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            QString name = QString("board_") + QString(col[j]) + QString(row[i]);
            boardButtons[i][j] = findChild<QPushButton*>(name);
            connect(boardButtons[i][j], &QPushButton::clicked, this, [this, i, j]() { handleClick(i, j); });
        }
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawBoard(){
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            Piece *piece = gamemanager.getBoard().getPiece(i, j);
            if(piece != nullptr)
                boardButtons[i][j]->setText(QString(piece->getSymbol()));
            else boardButtons[i][j]->setText(QString(""));
        }
    }
}

void MainWindow::on_start_Button_clicked()
{
    QElapsedTimer timer;
    timer.start();

    gamemanager.reset_game();
    drawBoard();

    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::handleClick(int row, int col){
    //첫 클릭일 때 (기물 선택)
    if(!clicked){
        Piece *select_piece = gamemanager.getBoard().getPiece(row, col);
        if(select_piece == nullptr) return;
        std::vector<std::vector<int>> validate_board = gamemanager.validateMove(select_piece);

        //선택된 기물 색 변화
        Position s = select_piece->getPosition();
        boardButtons[s.row][s.col]->setStyleSheet("background-color: #ffff53;");

        //이동 가능한 칸 색 변화
        for(int i=0; i<validate_board.size(); i++){
            boardButtons[validate_board[i][0]][validate_board[i][1]]->setStyleSheet("background-color: #b3e343;");
        }
    }

}


