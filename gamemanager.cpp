#include "gamemanager.h"
#include "piece.h"
#include "board.h"
#include "mymath.h"

GameManager::GameManager() {}

void GameManager::reset_game(){
    board.reset_board();
    currentTurn=1;
}

Board& GameManager::getBoard(){
    return board;
}

std::vector<std::vector<int>> GameManager::validateMove(Piece *p){
    Piece* (&squares)[8][8] = board.get_squares();
    std::vector<std::vector<int>> list;

    //기본
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){

            Position d;
            d.row = i, d.col = j;
            if(squares[i][j] == nullptr){
                if(p->canMove(d, squares)){
                    std::vector<int> v = {i, j};
                    list.push_back(v);
                }
            }
            else if(squares[i][j]->getColor() != p->getColor()){
                    if(p->canMove(d, squares)){
                        std::vector<int> v = {i, j};
                        list.push_back(v);
                    }
            }
        }
    }

    //앙파상
    if(p->whatPiece() == QString("p")){
        Position enpassant_target = board.get_enpassant_target();

        if(enpassant_target.row != -1){
            Position s = p->getPosition();
            if(MyAbs(enpassant_target.row - s.row) == 1 && MyAbs(enpassant_target.col - s.col) == 1){
                std::vector<int> v = {enpassant_target.row, enpassant_target.col};
                list.push_back(v);
            }
        }
    }

    //캐슬링
    if(p->whatPiece() == QString("k") && !board.isCheck(currentTurn)){
        King* king = dynamic_cast<King*>(p);

        if(!king->get_move()){
            //오른쪽 룩 체크
            bool flag =1;

            if(squares[king->getPosition().row][7] == nullptr)
                flag = 0;
            for(int i=5; i<7; i++){
                if(squares[king->getPosition().row][i] != nullptr)
                    flag = 0;
            }
            if(squares[king->getPosition().row][7] != nullptr  && squares[king->getPosition().row][7]->whatPiece() == QString("r")){
                Rook* rook = dynamic_cast<Rook*>(squares[king->getPosition().row][7]);
                if(rook->get_move())
                    flag = 0;
            }
            if(squares[king->getPosition().row][7] != nullptr  && squares[king->getPosition().row][7]->whatPiece() != QString("r")){
                flag = 0;
            }
            if(flag){
                std::vector<int> v = {king->getPosition().row, 6};
                list.push_back(v);
            }

            //왼쪽 룩 체크
            flag =1;
            if(squares[king->getPosition().row][0] == nullptr)
                flag = 0;
            for(int i=3; i>0; i--){
                if(squares[king->getPosition().row][i] != nullptr)
                    flag = 0;
            }
            if(squares[king->getPosition().row][0] != nullptr  && squares[king->getPosition().row][0]->whatPiece() == QString("r")){
                Rook* rook = dynamic_cast<Rook*>(squares[king->getPosition().row][0]);
                if(rook->get_move())
                    flag = 0;
            }
            if(squares[king->getPosition().row][7] != nullptr  && squares[king->getPosition().row][7]->whatPiece() != QString("r")){
                flag = 0;
            }
            if(flag){
                std::vector<int> v = {king->getPosition().row, 2};
                list.push_back(v);
            }
        }
    }

    //가능한곳만 남기기(이동시 체크가 되는곳은 제거)
    Position s = p->getPosition();
    for(int i=0; i<list.size(); i++){
        Position d;
        Board temp_board = board;
        d.row = list[i][0];
        d.col = list[i][1];
        temp_board.movePiece(s, d);
        if(temp_board.isCheck(currentTurn)){
            list.erase(list.begin() + i--);
        }
    }


    return list;
}

//마지막 열 폰 예외처리를 위해 만든 validateMove함수 오버로드
std::vector<std::vector<int>> GameManager::validateMove(Piece *p, bool flag){
    if(!flag) throw QString("validateMove 폰 이동 에러");

    Piece* (&squares)[8][8] = board.get_squares();
    std::vector<std::vector<int>> list;

    //기본
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){

            Position d;
            d.row = i, d.col = j;
            if(squares[i][j] == nullptr){
                if(p->canMove(d, squares)){
                    std::vector<int> v = {i, j};
                    list.push_back(v);
                }
            }
            else if(squares[i][j]->getColor() != p->getColor()){
                if(p->canMove(d, squares)){
                    std::vector<int> v = {i, j};
                    list.push_back(v);
                }
            }
        }
    }

    //가능한곳만 남기기(이동시 체크가 되는곳은 제거)
    Position s = p->getPosition();
    for(int i=0; i<list.size(); i++){
        Position d;
        Board temp_board = board;
        d.row = list[i][0];
        d.col = list[i][1];
        temp_board.movePiece(s, d, 1);
        if(temp_board.isCheck(currentTurn)){
            list.erase(list.begin() + i--);
        }
    }


    return list;
}

void GameManager::switchTurn(){
    currentTurn = !currentTurn;
}

bool GameManager::get_turn(){
    return currentTurn;
}

int GameManager::checkState(){

    //움직일 수 있는 공간이 있는가?
    bool flag = 1;

    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            Piece *p = board.getPiece(i, j);
            if(p == nullptr || p->getColor() != currentTurn) continue;


            //마지막열 폰 프로모션 예외처리
            if(p->whatPiece() == QString("p") && (p->getPosition().row == 1 || p->getPosition().row == 6)){
                std::vector<std::vector<int>> list_p = validateMove(p, 1);

                if(list_p.size() > 0) flag = 0;
            }

            else {
                std::vector<std::vector<int>> list = validateMove(p);

                //모든 같은 색의 piece에 대해서 움직일 수 있는곳이 하나라도 있으면 flag = 0;
                if(list.size() > 0) flag = 0;
            }

        }
    }

    //움직일 수 있는 공간 없음
    if(flag){
        //체크상태다? 체크메이트
        if(board.isCheck(currentTurn)) return 2;
        //체크가 없다? 스테일메이트
        else return 3;
    }

    //움직일 수 있는 공간 있음
    else{
        //체크
        if(board.isCheck(currentTurn)) return 1;
        else return 0;
    }

    return 0;
}