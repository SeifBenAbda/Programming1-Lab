#include "rook.h"
#include <iostream>
Rook::Rook(const std::string &displayString, Color color) : Piece(displayString,color)
{

}

bool Rook::isMovePossible(const Board &b, const Board::Move &m)
{

    if(m.to.col == m.from.col)
    {
        for(int i=m.from.row+1; i<m.to.row; i++)
        {
            if(!b.getPiece(i,m.to.col)->isEmpty())
                return false;
        }

        for(int i=m.from.row-1; i>m.to.row; i--)
        {
            if(!b.getPiece(i,m.to.col)->isEmpty())
                return false;
        }

        return true;
    }


    if(m.to.row == m.from.row)
    {
        for(int i=m.from.col+1; i<m.to.col; i++)
        {
            if(!b.getPiece(m.to.row,i)->isEmpty())
                return false;
        }

        for(int i=m.from.col-1; i>m.to.col; i--)
        {
            if(!b.getPiece(m.to.row,i)->isEmpty())
                return false;
        }

        return true;
    }
    return false;


}
