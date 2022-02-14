#include "knight.h"

Knight::Knight(const std::string &displayString, Color color) : Piece(displayString,color)
{

}

bool Knight::isMovePossible(const Board &b, const Board::Move &m)
{

    if(m.to.col == m.from.col + 2 || m.to.col == m.from.col - 2)
    {
        if(m.to.row == m.from.row + 1 || m.to.row == m.from.row - 1)
            return true;

        return false;
    }


    if(m.to.row == m.from.row + 2 || m.to.row == m.from.row - 2)
    {
        if(m.to.col == m.from.col + 1 || m.to.col == m.from.col - 1)
            return true;

        return false;
    }
    return false;
}
