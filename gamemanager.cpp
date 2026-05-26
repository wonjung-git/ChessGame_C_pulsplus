#include "gamemanager.h"
#include "piece.h"
#include "board.h"
#include <QDebug>

GameManager::GameManager() {}

void GameManager::reset_game(){
    board.reset_board();
}

Board& GameManager::getBoard(){
    return board;
}

std::vector<std::vector<int>> GameManager::validateMove(Piece *p){
    Piece* (&squares)[8][8] = board.get_squares();
    std::vector<std::vector<int>> list;

    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){

            Position d;
            d.row = i, d.col = j;
            qDebug() << i << j;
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

    return list;
}
