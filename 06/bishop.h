#ifndef BISHOP_H
#define BISHOP_H
#include "piece.h"

//Läufer
class Bishop : public Piece
{
    // Piece interface
    public:
        Bishop(const std::string& displayString, Color color);
        bool isMovePossible(const Board& b, const Board::Move& m);
};


#endif // BISHOP_H
