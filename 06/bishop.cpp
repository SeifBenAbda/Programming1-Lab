#include "bishop.h"

Bishop::Bishop(const std::string &displayString, Color color) : Piece(displayString,color)
{

}

bool Bishop::isMovePossible(const Board &b, const Board::Move &m)
{

    int numberOfMoving_x = m.to.row - m.from.row;
    int numberOfMoving_y = m.to.col - m.from.col;



    if(numberOfMoving_y >= 0)
    {
        if(numberOfMoving_x == numberOfMoving_y)
        {

            int counter = 1;
            for(int x = m.from.row +1; x<m.to.row; x++)
            {
                    if(!b.getPiece(x,m.from.col+counter)->isEmpty())
                        return false;
                    counter++;
            }
            return true;
        }

        if(numberOfMoving_x == numberOfMoving_y*-1)
        {

                int counter = 1;
                for(int x = m.from.row -1; x>m.to.row; x--)
                {
                        if(!b.getPiece(x,m.from.col+counter)->isEmpty())
                            return false;
                        counter++;
                }
            return true;
        }
        return false;
    }

    if(numberOfMoving_x*-1==numberOfMoving_y)
    {

            int counter = 1;
            for(int y = m.from.col-1; y>m.to.col; y--)
            {
                    if(!b.getPiece(m.from.row+counter,y)->isEmpty())
                        return false;
                    counter++;
            }
        return true;
    }

    if(numberOfMoving_x*-1==numberOfMoving_y*-1)
    {

            int counter = 1;
            for(int y = m.from.col-1; y>m.to.col; y--)
            {
                    if(!b.getPiece(m.from.row-counter,y)->isEmpty())
                        return false;
                    counter++;
            }
        return true;
    }
    return false;
}
