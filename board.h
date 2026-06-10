#ifndef BOARD_H
#define BOARD_H
#include "piece.h"


class Board
{
private:
    Piece* squares[8][8];

    //현재 보드의 앙파상 대상의 위치 저장
    Position enpassant_target;

public:
    Board();

    Board(Board& other);

    ~Board();

    Piece* getPiece(int row, int col);

    //현재 보드의 s위치의 기물을 d로 move하는 함수
    void movePiece(Position s, Position d);

    //체크 확인용 폰 프로모션 전용 movePiece함수 오버로드
    void movePiece(Position s, Position d, bool flag);

    void reset_board();

    Piece* (&get_squares())[8][8];

    Position get_enpassant_target();

    //현재 보드의 체크상태 확인 함수
    bool isCheck(bool color);

};

//s부터 d까지 직선 거리상에 다른 기물이 있는지 확인하는 함수
bool isPathClear(Position s, Position d, Piece* squares[8][8]);

#endif // BOARD_H