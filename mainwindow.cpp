#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "piece.h"
#include "board.h"
#include "gamemanager.h"
#include "QElapsedTimer"
#include <vector>
#include "winner_page.h"
#include <QDebug.h>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    try{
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

        //timer연결
        m_timer = new QTimer(this);
        m_timer->setInterval(1000);
        connect(m_timer, &QTimer::timeout, this, &MainWindow::onTick);
        ui->white_timer->display(w_time);
        ui->black_timer->display(b_time);

        ui->plainTextEdit->setReadOnly(true);
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::MainWindow 생성자 원인 모를 에러";
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawBoard(){
    try{
        for(int i=0; i<8; i++){
            for(int j=0; j<8; j++){
                Piece *piece = gamemanager.getBoard().getPiece(i, j);
                if(piece != nullptr)
                    boardButtons[i][j]->setText(QString(piece->getSymbol()));
                else boardButtons[i][j]->setText(QString(""));
            }
        }
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::drawBoard() 원인 모를 에러";
    }
}

void MainWindow::on_start_Button_clicked()
{
    try{
        b_time = w_time = 60*ui->time->value();
        gamemanager.reset_game();
        drawBoard();
        ui->stackedWidget->setCurrentIndex(1);
        m_timer->start();
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::on_start_Button_clicked() 원인 모를 에러";
    }
}

//기물의 이동가능한 경로위에 원 표시해주는 함수
void MainWindow::check_dot(int row, int col){
    try{
        QLabel* dot = new QLabel(boardButtons[row][col]);

        //dot 기본 설정
        dot->setObjectName("dot");
        dot->setFixedSize(30, 30);
        dot->setStyleSheet("background-color: rgba(0, 0, 0, 80);""border-radius: 15px;");

        //dot 위치
        dot->move((boardButtons[row][col]->width() - 30)/2, (boardButtons[row][col]->height() - 30)/2);
        dot->show();
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::check_dot() 원인 모를 에러";
    }
}

//dot 전체 지워주는 함수
void MainWindow::clear_dot(){
    try{
        for(int i=0; i<8; i++){
            for(int j=0; j<8; j++){
                QLabel* dot = boardButtons[i][j]->findChild<QLabel*>("dot");
                if(dot != nullptr)
                    delete dot;
                QLabel* select = boardButtons[i][j]->findChild<QLabel*>("select");
                if(select != nullptr)
                    delete select;
                QLabel* check = boardButtons[i][j]->findChild<QLabel*>("check");
                if(check != nullptr)
                    delete check;
            }
        }
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::clear_dot() 원인 모를 에러";
    }
}

void MainWindow::handleClick(int row, int col){
    try{
        //첫 클릭일 때 (기물 선택)
        if(!clicked){
            select_piece = gamemanager.getBoard().getPiece(row, col);
            if(select_piece == nullptr || select_piece->getColor() != gamemanager.get_turn()) return;

            //폰일 경우 가능한 칸 예외처리(프로모션 때문에)
            if(select_piece->whatPiece() == QString("p") && (select_piece->getPosition().row == 1 || select_piece->getPosition().row == 6))
                validate_board = gamemanager.validateMove(select_piece, 1);
            else validate_board = gamemanager.validateMove(select_piece);

            //선택된 기물 색 변화
            {
                QLabel* select = new QLabel(boardButtons[row][col]);

                //select 기본 설정
                select->setObjectName("select");
                select->setFixedSize(boardButtons[row][col]->width(), boardButtons[row][col]->height());
                select->setStyleSheet("background-color: rgba(255, 255, 127, 80);");

                //select 위치
                select->move(0, 0);
                select->show();
            }

            //이동 가능한 칸 색 변화
            for(int i=0; i<validate_board.size(); i++){
                check_dot(validate_board[i][0], validate_board[i][1]);
            }
            clicked = !clicked;
        }
        //두번째 클릭일 때
        else{
            bool flag = 0;
            for(int i=0; i<validate_board.size(); i++){
                if(validate_board[i][0] == row && validate_board[i][1] == col){
                    flag = 1;
                    break;
                }
            }

            //이동가능한 칸일 때
            if(flag){
                Position d;
                d.row = row, d.col = col;

                //기보 추가
                Position s = select_piece->getPosition();
                char s_r = '8' - s.row, s_c = 'a' + s.col, d_r = '8' - d.row, d_c = 'a' + d.col, turn = gamemanager.get_turn() ? 'W' : 'B';
                QString move = QString(turn) + QString("  ") + QString(select_piece->whatPiece()).toUpper() + QString(s_c) + QString(s_r) + QString("->") + QString(d_c) + QString(d_r);
                ui->plainTextEdit->appendPlainText(move);

                gamemanager.getBoard().movePiece(select_piece->getPosition(), d);
                drawBoard();
                clear_dot();
                clicked = !clicked;
                gamemanager.switchTurn();
                updateStatus();
            }
            //이동가능하지 않은 칸일 때
            else{
                clear_dot();
                updateStatus();

                Piece* temp_select = gamemanager.getBoard().getPiece(row, col);
                if(temp_select != nullptr && select_piece->getColor() != temp_select->getColor()){
                    clicked = !clicked;
                    return;
                }

                select_piece = gamemanager.getBoard().getPiece(row, col);
                if(select_piece == nullptr){
                    clicked = !clicked;
                    return;
                }

                //폰일 경우 가능한 칸 예외처리(프로모션 때문에)
                if(select_piece->whatPiece() == QString("p") && (select_piece->getPosition().row == 1 || select_piece->getPosition().row == 6))
                    validate_board = gamemanager.validateMove(select_piece, 1);
                else validate_board = gamemanager.validateMove(select_piece);

                //선택된 기물 색 변화
                {
                    QLabel* select = new QLabel(boardButtons[row][col]);

                    //select 기본 설정
                    select->setObjectName("select");
                    select->setFixedSize(boardButtons[row][col]->width(), boardButtons[row][col]->height());
                    select->setStyleSheet("background-color: rgba(255, 255, 127, 80);");

                    //select 위치
                    select->move(0, 0);
                    select->show();
                }

                //이동 가능한 칸 색 변화
                for(int i=0; i<validate_board.size(); i++){
                    check_dot(validate_board[i][0], validate_board[i][1]);
                }

            }

        }
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::handleClick() 원인 모를 에러";
    }
}

void MainWindow::updateStatus(){
    try{
        //Turn글씨 업데이트
        if(gamemanager.get_turn()){
            ui->Turn1->setText(QString("Current Turn: White"));
            ui->Turn2->setText(QString("white to move"));
        }
        else {
            ui->Turn1->setText(QString("Current Turn: Black"));
            ui->Turn2->setText(QString("Black to move"));
        }

        //상태 체크
        {
            int state = gamemanager.checkState();

            //체크
            if(state == 1){
                Position kingPos;
                Piece* (&squares)[8][8] = gamemanager.getBoard().get_squares();

                for(int i=0; i<8; i++){
                    for(int j=0; j<8; j++){
                        if(squares[i][j] != nullptr && squares[i][j]->getColor() == gamemanager.get_turn() && squares[i][j]->whatPiece() == QString("k")){
                            kingPos.row = i;
                            kingPos.col = j;
                            break;
                        }
                    }
                }

                QLabel* check = new QLabel(boardButtons[kingPos.row][kingPos.col]);

                //check 기본 설정
                check->setObjectName("check");
                check->setFixedSize(boardButtons[kingPos.row][kingPos.col]->width(), boardButtons[kingPos.row][kingPos.col]->height());
                check->setStyleSheet("background-color: rgba(255, 57, 57, 80);");

                //check 위치
                check->move(0, 0);
                check->show();
            }
            //체크메이트
            else if(state == 2){
                m_timer->stop();
                Position kingPos;
                Piece* (&squares)[8][8] = gamemanager.getBoard().get_squares();

                for(int i=0; i<8; i++){
                    for(int j=0; j<8; j++){
                        if(squares[i][j] != nullptr && squares[i][j]->getColor() == gamemanager.get_turn() && squares[i][j]->whatPiece() == QString("k")){
                            kingPos.row = i;
                            kingPos.col = j;
                            break;
                        }
                    }
                }

                QLabel* check = new QLabel(boardButtons[kingPos.row][kingPos.col]);

                //check 기본 설정
                check->setObjectName("check");
                check->setFixedSize(boardButtons[kingPos.row][kingPos.col]->width(), boardButtons[kingPos.row][kingPos.col]->height());
                check->setStyleSheet("background-color: rgba(255, 57, 57, 80);");

                //check 위치
                check->move(0, 0);
                check->show();

                ui->plainTextEdit->appendPlainText(QString("CheckMate!"));

                winner_page dialog;
                dialog.set_winner(!gamemanager.get_turn());
                dialog.exec();

                on_ResetButton_clicked();

            }
            //스테일메이트
            else if(state == 3){
                m_timer->stop();
                winner_page dialog;

                ui->plainTextEdit->appendPlainText(QString("StaleMate!"));

                dialog.set_winner(2);
                dialog.exec();

                on_ResetButton_clicked();
            }
        }
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::updateStatus() 원인 모를 에러";
    }
}

void MainWindow::on_ResetButton_clicked()
{
    try{
        m_timer->stop();
        validate_board.clear();
        clear_dot();
        ui->stackedWidget->setCurrentIndex(0);
        ui->plainTextEdit->clear();
        gamemanager.reset_game();
        clicked = 0;
    }
    catch(const std::exception& e){
        qDebug() << e.what();
    }
    catch(QString e){
        qDebug() << e;
    }
    catch(...){
        qDebug() << "mainwindow::on_ResetButton_clicked() 원인 모를 에러";
    }
}

void MainWindow::onTick(){
    if(gamemanager.get_turn()){
        w_time--;
        if(w_time <= 0){
            ui->white_timer->display(w_time);
            m_timer->stop();
            timeOut(1);
        }
    }
    else{
        b_time--;
        if(b_time <= 0){
            ui->black_timer->display(b_time);
            m_timer->stop();
            timeOut(0);
        }
    }

    ui->white_timer->display(w_time);
    ui->black_timer->display(b_time);
}
void MainWindow::timeOut(bool color){
    winner_page dialog;
    dialog.timeOut_winner(!color);
    dialog.exec();

    on_ResetButton_clicked();
}
