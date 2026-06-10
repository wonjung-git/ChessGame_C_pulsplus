#include "board.h"
#include "mymath.h"
#include "promotion_widget.h"

Board::Board() {
    for(int i =0; i<8; i++)
        for(int j=0; j<8; j++)
            squares[i][j] = nullptr;
    enpassant_target.row = -1;
    enpassant_target.col = -1;
}

Board::Board(Board& other) {
    for(int i =0; i<8; i++)
        for(int j=0; j<8; j++){
            if(other.squares[i][j] == nullptr)
                squares[i][j] = nullptr;
            else{
                Piece *p = other.squares[i][j];
                QString r = p->whatPiece();
                bool color = p->getColor();
                Position position = p->getPosition();

                if(r == QString("k")) squares[i][j] = new King(color, position.row, position.col);
                else if(r == QString("q")) squares[i][j] = new Queen(color, position.row, position.col);
                else if(r == QString("r")) squares[i][j] = new Rook(color, position.row, position.col);
                else if(r == QString("b")) squares[i][j] = new Bishop(color, position.row, position.col);
                else if(r == QString("n")) squares[i][j] = new Knight(color, position.row, position.col);
                else if(r == QString("p")) squares[i][j] = new Pawn(color, position.row, position.col);
            }
        }
    enpassant_target = other.enpassant_target;
}

Board::~Board(){
    for(int i =0; i<8; i++)
        for(int j=0; j<8; j++)
            delete squares[i][j];
}

Piece* Board::getPiece(int row, int col){
    return squares[row][col];
}

void Board::movePiece(Position s, Position d){
    //앙파상
    enpassant_target.row = -1;
    enpassant_target.col = -1;

    if(squares[s.row][s.col]->whatPiece() == QString("p")){
        if(MyAbs(d.row - s.row) == 2){
            enpassant_target.row = (s.row + d.row)/2;
            enpassant_target.col = s.col;
        }

        if(d.col != s.col && squares[d.row][d.col] == nullptr){
            delete squares[s.row][d.col];
            squares[s.row][d.col] = nullptr;
        }
        Pawn* pawn = dynamic_cast<Pawn*>(squares[s.row][s.col]);
        pawn->p_move();
    }

    //캐슬링
    {
        if(squares[s.row][s.col]->whatPiece() == QString("k")){
            if(MyAbs(d.col-s.col) == 2){
                //킹 사이드 캐슬링
                if(s.col < d.col){
                    squares[s.row][s.col+1] = squares[s.row][7];
                    squares[s.row][s.col+1]->position_change(Position{s.row, s.col+1});

                    squares[s.row][7] = nullptr;
                }
                //퀸 사이드 캐슬링
                else{
                    squares[s.row][s.col-1] = squares[s.row][0];
                    squares[s.row][s.col-1]->position_change(Position{s.row, s.col-1});

                    squares[s.row][0] = nullptr;
                }
            }
        }
    }
    if(squares[s.row][s.col]->whatPiece() == QString("r")){
        Rook* rook = dynamic_cast<Rook*>(squares[s.row][s.col]);
        rook->r_move();
    }
    if(squares[s.row][s.col]->whatPiece() == QString("k")){
        King* king = dynamic_cast<King*>(squares[s.row][s.col]);
        king->k_move();
    }

    //목적지에 이동
    if(squares[d.row][d.col] != nullptr)
        delete squares[d.row][d.col];

    squares[d.row][d.col] = squares[s.row][s.col];
    squares[d.row][d.col]->position_change(d);

    //원래 있던곳 비우기
    squares[s.row][s.col] = nullptr;

    //폰 프로모션
    if(squares[d.row][d.col]->whatPiece() == QString("p")){
        //White일때
        if(squares[d.row][d.col]->getColor()){
            if(d.row == 0){
                promotion_widget dialog;
                dialog.exec();
                char result = dialog.get_promotion();

                switch (result){
                case 'q':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Queen(1, d.row, d.col);
                    break;
                case 'r':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Rook(1, d.row, d.col);
                    break;
                case 'b':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Bishop(1, d.row, d.col);
                    break;
                case 'n':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Knight(1, d.row, d.col);
                    break;
                }
            }
        }
        //Black일때
        else{
            if(d.row == 7){
                promotion_widget dialog;
                dialog.exec();
                char result = dialog.get_promotion();

                switch (result){
                case 'q':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Queen(0, d.row, d.col);
                    break;
                case 'r':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Rook(0, d.row, d.col);
                    break;
                case 'b':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Bishop(0, d.row, d.col);
                    break;
                case 'n':
                    delete squares[d.row][d.col];
                    squares[d.row][d.col] = new Knight(0, d.row, d.col);
                    break;
                }
            }
        }
    }
}

void Board::movePiece(Position s, Position d, bool flag){
    if(!flag) throw QString("movePiece 폰 이동 에러");

    //목적지에 이동
    if(squares[d.row][d.col] != nullptr)
        delete squares[d.row][d.col];

    squares[d.row][d.col] = squares[s.row][s.col];
    squares[d.row][d.col]->position_change(d);

    //원래 있던곳 비우기
    squares[s.row][s.col] = nullptr;

}

bool isPathClear(Position s, Position d, Piece* squares[8][8]){

    //도착지와 색이 같으면 못감
    if(squares[s.row][s.col] != nullptr && squares[d.row][d.col] != nullptr)
        if(squares[s.row][s.col]->getColor() == squares[d.row][d.col]->getColor())
            return 0;

    //대각선일때
    if(s.row != d.row && s.col != d.col){
        //아래 방향
        if(s.row < d.row){
            //오른쪽 방향
            if(s.col < d.col){
                for(int i=s.row+1, j=s.col+1; i<d.row && j<d.col;i++, j++){
                    if(squares[i][j] != nullptr) return 0;
                }
            }
            //왼쪽 방향
            else{
                for(int i=s.row+1, j=s.col-1; i<d.row && j>d.col;i++, j--){
                    if(squares[i][j] != nullptr) return 0;
                }
            }
        }
        //위 방향
        else{
            //오른쪽 방향
            if(s.col < d.col){
                for(int i=s.row-1, j=s.col+1; i>d.row && j<d.col;i--, j++){
                    if(squares[i][j] != nullptr) return 0;
                }
            }
            //왼쪽 방향
            else{
                for(int i=s.row-1, j=s.col-1; i>d.row && j>d.col;i--, j--){
                    if(squares[i][j] != nullptr) return 0;
                }
            }
        }
    }

    //좌우 직선일때
    else if(s.row == d.row){
        //오른쪽 방향
        if(s.col < d.col){
            for(int i=s.row, j=s.col+1; j<d.col; j++){
                if(squares[i][j] != nullptr) return 0;
            }
        }
        //왼쪽 방향
        else{
            for(int i=s.row, j=s.col-1; j>d.col; j--){
                if(squares[i][j] != nullptr) return 0;
            }
        }
    }

    //위아래 직선일때
    else{
        //아래쪽 방향
        if(s.row < d.row){
            for(int i=s.row+1, j=s.col; i<d.row; i++){
                if(squares[i][j] != nullptr) return 0;
            }
        }
        //위쪽 방향
        else{
            for(int i=s.row-1, j=s.col; i>d.row; i--){
                if(squares[i][j] != nullptr) return 0;
            }
        }
    }

    //전부에서 안걸렸을땐 True
    return 1;
}

void Board::reset_board(){
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            delete squares[i][j];
            squares[i][j] = nullptr;
        }
    }

    //흑 쪽 기물
    squares[0][0] = new Rook(0, 0, 0);
    squares[0][1] = new Knight(0, 0, 1);
    squares[0][2] = new Bishop(0, 0, 2);
    squares[0][3] = new Queen(0, 0, 3);
    squares[0][4] = new King(0, 0, 4);
    squares[0][5] = new Bishop(0, 0, 5);
    squares[0][6] = new Knight(0, 0, 6);
    squares[0][7] = new Rook(0, 0, 7);
    for(int i=0; i<8; i++){
        squares[1][i] = new Pawn(0, 1, i);
    }

    //백 쪽 기물
    squares[7][0] = new Rook(1, 7, 0);
    squares[7][1] = new Knight(1, 7, 1);
    squares[7][2] = new Bishop(1, 7, 2);
    squares[7][3] = new Queen(1, 7, 3);
    squares[7][4] = new King(1, 7, 4);
    squares[7][5] = new Bishop(1, 7, 5);
    squares[7][6] = new Knight(1, 7, 6);
    squares[7][7] = new Rook(1, 7, 7);
    for(int i=0; i<8; i++){
        squares[6][i] = new Pawn(1, 6, i);
    }

    for(int i=2; i<6; i++){
        for(int j=0; j<8; j++){
            squares[i][j] = nullptr;
        }
    }

    enpassant_target.row = -1;
    enpassant_target.col = -1;
}

Piece* (&Board::get_squares())[8][8] {
    return squares;
}

Position Board::get_enpassant_target(){
    return enpassant_target;
}

bool Board::isCheck(bool color){
    //king 찾기
    Position kingPos;

    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            if(squares[i][j] != nullptr && squares[i][j]->getColor() == color && squares[i][j]->whatPiece() == QString("k")){
                kingPos.row = i;
                kingPos.col = j;
            }
        }
    }

    //모든 기물에 대해 브루트 포스
    //공격 가능한 기물이 있는지
    for(int i=0; i<8; i++){
        for(int j=0; j<8; j++){
            if(squares[i][j] != nullptr && squares[i][j]->getColor() != color && squares[i][j]->canMove(kingPos, squares)){
                return 1;
            }
        }
    }

    return 0;
}
