#include "part.h"

Part::Part(int row, int col):m_row(row),m_col(col),m_status(0){
}

bool Part::isDamaged() const{
   if(m_status==0){
       return false ;
   }
   return true ;
}


void Part::setDamaged(){
    m_status = 1 ;
}

int Part::getRow() const{
    return  m_row;
}


int Part::getCol() const{
     return  m_col;
}
