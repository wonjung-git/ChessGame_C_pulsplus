#include "piece.h"
#include "board.h"
#include "mymath.h"

Piece::Piece() {}
Piece::~Piece() {}

bool Piece::getColor(){
    return color;
}

void Piece::position_change(Position d){
    position = d;
}

Position Piece::getPosition(){
    return position;
}

QString Piece::whatPiece() {
    return QString("");
}

King::King(bool c, int row, int col){
    color = c;
    position.row = row;
    position.col = col;
}

bool King::canMove(Position d, Piece* squares[8][8]) {
    if(MyAbs(d.row-position.row)>1 || MyAbs(d.col-position.col)>1) return 0;
    else return 1;
}

QString King::getSymbol() {
    if(color) return "♔";
    else return "♚";
}

QString King::whatPiece() {
    return QString('k');
}

void King::k_move() {
    move = 1;
}

bool King::get_move() {
    return move;
}

Queen::Queen(bool c, int row, int col){
    color = c;
    position.row = row;
    position.col = col;
}

bool Queen::canMove(Position d, Piece* squares[8][8]) {
    if((MyAbs(d.row-position.row) != MyAbs(d.col-position.col)) && (position.row != d.row && position.col != d.col)) return 0;

    return isPathClear(position, d, squares);
}

QString Queen::getSymbol() {
    if(color) return "♕";
    else return "♛";
}

QString Queen::whatPiece() {
    return QString('q');
}

Rook::Rook(bool c, int row, int col){
    color = c;
    position.row = row;
    position.col = col;
}

bool Rook::canMove(Position d, Piece* squares[8][8]) {
    if(position.row != d.row && position.col != d.col) return 0;

    return isPathClear(position, d, squares);
}

QString Rook::getSymbol() {
    if(color) return "♖";
    else return "♜";
}

QString Rook::whatPiece() {
    return QString('r');
}

void Rook::r_move() {
    move = 1;
}

bool Rook::get_move() {
    return move;
}

Bishop::Bishop(bool c, int row, int col){
    color = c;
    position.row = row;
    position.col = col;
}

bool Bishop::canMove(Position d, Piece* squares[8][8]) {
    if(MyAbs(d.row-position.row) != MyAbs(d.col-position.col)) return 0;

    return isPathClear(position, d, squares);
}

QString Bishop::getSymbol() {
    if(color) return "♗";
    else return "♝";
}

QString Bishop::whatPiece() {
    return QString('b');
}

Knight::Knight(bool c, int row, int col){
    color = c;
    position.row = row;
    position.col = col;
}

bool Knight::canMove(Position d, Piece* squares[8][8]) {
    int row = MyAbs(d.row-position.row);
    int col = MyAbs(d.col-position.col);

    bool result = (row == 2 && col == 1) || (row == 1 && col == 2);

    return result;
}

QString Knight::getSymbol() {
    if(color) return "♘";
    else return "♞";
}

QString Knight::whatPiece() {
    return QString('n');
}

Pawn::Pawn(bool c, int row, int col){
    color = c;
    position.row = row;
    position.col = col;
}

bool Pawn::canMove(Position d, Piece* squares[8][8]) {
    //White일때
    if(color){
        //앞 한칸
        if(d.row == position.row - 1 && d.col == position.col && squares[d.row][d.col] == nullptr)
            return 1;

        //대각선 공격 가능 한칸
        if(d.row == position.row - 1 && ((d.col == position.col-1) || (d.col == position.col+1)) && squares[d.row][d.col] != nullptr)
            return 1;

        //첫 move면 2칸 앞도 가능
        if(move==0 && d.row == position.row - 2 && d.col == position.col && squares[d.row][d.col] == nullptr && isPathClear(position, d, squares))
            return 1;

        return 0;
    }
    //black일때
    else{
        //밑 한칸
        if(d.row == position.row + 1 && d.col == position.col && squares[d.row][d.col] == nullptr)
            return 1;

        //대각선 공격 가능 한칸
        if(d.row == position.row + 1 && ((d.col == position.col-1) || (d.col == position.col+1)) && squares[d.row][d.col] != nullptr)
            return 1;

        //첫 move면 2칸 뒤도 가능
        if(move==0 && d.row == position.row + 2 && d.col == position.col && squares[d.row][d.col] == nullptr && isPathClear(position, d, squares))
            return 1;

        return 0;
    }

}

QString Pawn::getSymbol() {
    if(color) return "♙";
    else return "♟";
}

QString Pawn::whatPiece() {
    return QString('p');
}

void Pawn::p_move(){
    move = 1;
}
