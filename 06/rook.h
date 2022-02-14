#ifndef ROOK_H
#define ROOK_H
#include "piece.h"

//Springer
class Rook : public Piece
{

    public:
        Rook(const std::string& displayString, Color color);
        bool isMovePossible(const Board& b, const Board::Move& m);
};

#endif // ROOK_H
