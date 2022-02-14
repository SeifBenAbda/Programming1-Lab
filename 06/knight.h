#ifndef KNIGHT_H
#define KNIGHT_H

#include "piece.h"

//Turm
class Knight : public Piece
{

    public:
        Knight(const std::string& displayString, Color color);
        bool isMovePossible(const Board& b, const Board::Move& m);
};


#endif // KNIGHT_H
