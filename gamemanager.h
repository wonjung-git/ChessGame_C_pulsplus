#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H
#include "piece.h"
#include "board.h"

class GameManager
{
private:
    //black=0, white=1
    bool currentTurn=1;

    Board board;

public:
    GameManager();

    //허용되는 움직임인지 체크
    std::vector<std::vector<int>> validateMove(Piece *p);

    //마지막 열 폰 예외처리를 위해 만든 validateMove함수 오버로드
    std::vector<std::vector<int>> validateMove(Piece *p, bool flag);

    //체크메이트 등의 상태 체크
    //0=아무 상황 아님, 1=체크, 2= 체크메이트, 3=스테일메이트
    int checkState();

    //턴 변경
    void switchTurn();

    //게임 초기화
    void reset_game();

    Board& getBoard();

    bool get_turn();
};

#endif // GAMEMANAGER_H
