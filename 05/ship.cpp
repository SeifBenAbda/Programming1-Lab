#include "ship.h"
#include <stdexcept>
#include<iostream>

Ship::Ship(){

}


Ship::Ship(int row, int col, int lengthOfShip, Direction direction){
   //create parts for every ship
    m_parts.push_back(Part(row,col)) ;
    for( int i = 0 ; i<lengthOfShip-1;i++){
        if(direction==Direction::north){
            row-- ;
            m_parts.push_back(Part(row,col)) ;
        }
        if(direction==Direction::east){
            col++ ;
            m_parts.push_back(Part(row,col)) ;
        }
        if(direction==Direction::south){
            row++ ;
            m_parts.push_back(Part(row,col)) ;
        }
        if(direction==Direction::west){
            col-- ;
            m_parts.push_back(Part(row,col)) ;
        }
    }
}
bool Ship::hasPartIn(int row, int col){
    int foundPart = 0 ;
    for(unsigned long int i=0;i<m_parts.size();i++){
        int col1 = m_parts.at(i).getCol() ;
        int row1 = m_parts.at(i).getRow() ;
        if(col1==col  && row1==row){

            foundPart = foundPart+1 ;

        }
    }
    return foundPart!=0 ;
}

Part& Ship::getPartIn(int row, int col){
    for(unsigned long int i = 0 ; i < m_parts.size();i++){
        if(m_parts[i].getCol()==col && m_parts[i].getRow()==row){
            return m_parts.at(i) ;
        }
    }
    throw std::invalid_argument( "Ship doesn't have the specific part " );
}

bool Ship::isDamaged(){
    for(unsigned long int i = 0 ; i < m_parts.size();i++){
        if(m_parts.at(i).isDamaged()){
            return true ;
        }
    }
    return false ;
}

bool Ship::isSunk(){
    int damagedParts = 0 ;
    for(unsigned long int i = 0 ; i < m_parts.size();i++){
        if(isDamaged()){
            damagedParts++ ;
        }
    }
//    std::cout<<"Damaged Parts for this Ship is "<<damagedParts<<std::endl ;
    return damagedParts==(int)m_parts.size() ;
}





