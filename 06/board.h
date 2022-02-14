#ifndef BOARD_H
#define BOARD_H

#include <array>
class Piece;

class Board
{
    public:
        Board();
        void play();
        Board(const Board& og);
        ~Board();
        int size();
        Piece* getPiece(int row,int col) const;
        friend class Rook;

        struct Pos
        {
            int col;
            int row;
        };
        struct Move
        {
            Pos from;
            Pos to;
        };

    private:
        void printBoard();
        std::array<std::array<Piece*, 8>, 8> m_board;
};

#endif // BOARD_H
