#ifndef PIECE_H
#define PIECE_H
#include "QString"

struct Position{
    int row;
    int col;
};

class Piece
{
protected:
    //0은 black, 1이 white
    bool color;

    Position position;

public:
    Piece();
    virtual ~Piece();
    bool virtual canMove(Position d, Piece* squares[8][8]) = 0;
    bool getColor();
    void position_change(Position d);
    Position getPosition();
    QString virtual getSymbol() = 0;
    QString virtual whatPiece();
};

class King : public Piece
{
private:
    bool move=0;
public:
    King(bool c, int row, int col);

    bool canMove(Position d, Piece* squares[8][8]) override;
    QString getSymbol() override;
    QString whatPiece() override;

    void k_move();
    bool get_move();
};

class Queen : public Piece
{
public:
    Queen(bool c, int row, int col);

    bool canMove(Position d, Piece* squares[8][8]) override;
    QString getSymbol() override;
    QString whatPiece() override;
};

class Rook : public Piece
{
private:
    bool move=0;
public:
    Rook(bool c, int row, int col);

    bool canMove(Position d, Piece* squares[8][8]) override;
    QString getSymbol() override;
    QString whatPiece() override;
    void r_move();
    bool get_move();
};

class Bishop : public Piece
{
public:
    Bishop(bool c, int row, int col);

    bool canMove(Position d, Piece* squares[8][8]) override;
    QString getSymbol() override;
    QString whatPiece() override;
};

class Knight : public Piece
{
public:
    Knight(bool c, int row, int col);

    bool canMove(Position d, Piece* squares[8][8]) override;
    QString getSymbol() override;
    QString whatPiece() override;
};

class Pawn : public Piece
{
private:
    //첫 움직임 체크용 변수
    bool move=0;

    //앙파상 가능 체크용 변수
    bool enpassant = 0;
public:
    Pawn(bool c, int row, int col);

    bool canMove(Position d, Piece* squares[8][8]) override;
    QString getSymbol() override;
    QString whatPiece() override;
    void p_move();
};

#endif // PIECE_H
