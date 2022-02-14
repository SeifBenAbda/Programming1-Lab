#ifndef QUEEN_H
#define QUEEN_H
#include "piece.h"

//Dame
class Queen : public Piece
{

    public:
        Queen(const std::string& displayString, Color color);

};


#endif // QUEEN_H
