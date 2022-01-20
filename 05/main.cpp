#include <iostream>
using std::cin;
using std::cout;
using std::endl;

#include "battleship.h"

//-----Seifeddine Ben Abda & Nuhan Dincer-------//


//----UPDATE V0.02--------//
/*
 * Fixed the number of random shiffs on board from 4 to 10
 * Fixed the Intersection problem between random shiffs when they are placed
*/
//-----------------------//


int main()
{

 Battleship bs = Battleship("TEST 1","TEST 2 ") ;
 bs.play() ;



//    Ship s = Ship(5,3,5,Direction::east) ;
//    bool x = s.hasPartIn(5,3) ;

  return 0;
}
