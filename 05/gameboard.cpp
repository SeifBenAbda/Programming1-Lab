#include "gameboard.h"
#include <algorithm>
#include <iostream>
#include <random>
using namespace std ;

array<array<string, 10>, 10> myboard ;
//default constructor
GameBoard::GameBoard(){
    for(unsigned long int i = 0 ; i<m_enemyBoard.size();i++){
        for(unsigned long int j = 0 ; j<m_enemyBoard.size();j++){
            m_enemyBoard[i][j] = '.' ;
        }
    }
}

void addShipsToBoard(array<Ship,10> ships){
   for(int i=0;i<4;i++){
      for(int k=0;k<10;k++){
          for(int f=0;f<10;f++){
              if(ships[i].hasPartIn(k,f)){
                  //row of my ship
                  cout<<"ROW : "<<k<<endl ;
                  cout<<"COl : "<<f<<endl ;
                  cout<<"-----------"<<endl ;
                  if(ships[i].isSunk()){
                      myboard[k][f] = 'S' ;
                  }else if(ships[i].isDamaged()){
                      myboard[k][f] = 'X' ;
                  }else{
                      myboard[k][f] = to_string(k) ;
                  }
              }
          }
      }
   }
}

void initializeMyBoard(){
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            myboard[i][j] = '.' ;
        }
    }
}

void GameBoard::printBoard(){
    initializeMyBoard() ;
    addShipsToBoard(m_ships) ;
    for(int i=0;i<10;i++){
        for(int j = 0 ; j<10;j++){
            cout<<myboard[i][j]<<" " ;
        }
        cout<<endl ;
    }
}

void GameBoard::printEnemyBoard(){
    for(unsigned long int i=0 ; i<m_enemyBoard.size();i++){
        for(unsigned long int j=0 ; i<m_enemyBoard[i].size();i++){
            cout<<m_enemyBoard[i][j]<<" | " ;
        }
        cout<<endl ;
    }
}

bool GameBoard::hit(int row, int col){
    for(unsigned int sIndex=0;sIndex<GameBoard::m_ships.size();sIndex++){
        if(GameBoard::m_ships[sIndex].hasPartIn(row,col)){
            return true ;
            break ;
        }
    }
    return false ;
}

void GameBoard::mark(int row, int col, bool wasHit){
    if(wasHit){
        for(unsigned long int i = 0 ;i<10;i++){
            // A HIT IN THE WATER
            if(m_ships[i].hasPartIn(row,col)==false){
                m_enemyBoard[row][col] = 'O' ;
            }
             // A HIT IN THE SHIP
            if(m_ships[i].hasPartIn(row,col)){
                 m_enemyBoard[row][col] = 'X' ;
            }
        }
    }else{
        //NOT A HIT
        m_enemyBoard[row][col] = '.' ;
    }
}

//returns the name of the ship depending of the random number given between 1 and 4
string getNameOfShip(int randomNumber){
    switch (randomNumber) {
        case 1:
            return "Dreadnought";
        break ;
        case 2:
            return "Cruisers";
        break ;
        case 3:
            return "Destroyers";
        break ;
        case 4:
            return "Submarines";
        break ;
    default: return "";
    }
}

//returns a random number between a specific range
int generateRandom(int range_from , int range_to){
    std::random_device rand_dev;
    std::mt19937   generator(rand_dev());
    std::uniform_int_distribution<int>  distr(range_from, range_to);

    return distr(generator);
}

//check if there in an Intersection with previous placed ships vertically
bool hasIntersection_Vertic(int k ,vector<Ship> & myShips, int numberOfParts ,int randomRow , int randomCol){
    if(k==0){
        return false ;
    }else{
        for(int sIndex=k-1;sIndex==0;sIndex--){
            Ship s = myShips[sIndex] ;
            //check the field of start of my ship + number of parts -> last field that may contain my ship that need to be placed
            int lastFieldRow = randomRow + numberOfParts ;
            if(s.hasPartIn(lastFieldRow,randomCol) || s.hasPartIn(randomRow,randomCol)){
                // this means that the last field already contains one other ship elements
                //or
                // first field of our ship is already token from an other ship
                return true ;
                break;
            }else{
                // check in between fields -> in case there is a ship in between begin and end placed horizentally
                for(int f = randomRow+1 ; f<randomRow+numberOfParts;f++){
                    //once we find an element of a pervious ship in the specified field , its over we can't place our ship on these fields
                    if(s.hasPartIn(f,randomCol)){
                        return true ;
                        break ;
                    }
                }
            }

        }
        return false ;
    }
}

//check if there in an Intersection with previous placed ships horizentally
bool hasIntersection_Horiz(int k ,vector<Ship> & myShips, int numberOfParts ,int randomRow , int randomCol){
    if(k==0){
        return false ;
    }else{
        for(int sIndex=k-1;sIndex==0;sIndex--){
            Ship s = myShips[sIndex] ;
            //check the field of start of my ship + number of parts -> last field that may contain my ship that need to be placed
            int lastFieldCol= randomCol + numberOfParts ;
            if(s.hasPartIn(randomRow,lastFieldCol) || s.hasPartIn(randomRow,randomCol)){
                // this means that the last field already contains one other ship elements
                //or
                // first field of our ship is already token from an other ship
                return true ;
                break;
            }else{
                // check in between fields -> in case there is a ship in between begin and end placed horizentally
                for(int f = randomCol+1 ; f<randomCol+numberOfParts;f++){
                    //once we find an element of a pervious ship in the specified field , its over we can't place our ship on these fields
                    if(s.hasPartIn(randomRow,f)){
                        return true ;
                        break ;
                    }
                }
            }

        }
        return false ;
    }
}

//check if we are out of the gameboard vertically and if there is an Intersection vertically
bool checkPLacingVertically(int randomRow,int randomCol,int randomDirec,int numberOfParts,int k , vector<Ship>& arr){


    bool imOutUp = randomRow-numberOfParts<0 ;
    bool imOutDown = randomRow+numberOfParts>9 ;

    //we check if the ship may go out of the field depending of the direction .
    bool check_Out_from_Direction = randomDirec==0?imOutUp:imOutDown ;

    //check if we are placing the first Ship
    if( check_Out_from_Direction|| hasIntersection_Vertic(k,arr,numberOfParts,randomRow,randomCol)==true){
           return false ;
    }
    return true ;
}

//check if we are out of the gameboard horizentally and if there is an Intersection horizentally
bool checkPlacingHorizentally(int randomCol,int randomRow,int randomDirec,int numberOfParts,int k , vector<Ship>& arr){
    bool imOutRight = randomCol-numberOfParts<0 ;
    bool imOutLeft= randomCol+numberOfParts>9 ;

    //we check if the ship may go out of the field depending of the direction .
    bool check_Out_from_Direction = randomDirec==1?imOutRight:imOutLeft ;

    //check if we are placing the first Ship
    if( check_Out_from_Direction|| hasIntersection_Horiz(k,arr,numberOfParts,randomRow,randomCol)==true){
           return false ;
    }
    return true ;
}

//returns the number of parts of the random ship depending of her name
int getNumberOfParts(string nameOfShip){
   if(nameOfShip=="Dreadnought"){
       return 1;
   }
   else if(nameOfShip=="Cruisers"){
        return 2;
   }
   else if(nameOfShip=="Destroyers"){
        return 3;
   }
   else{
        return 4;
   }
}

//Returns the direction of the ship depends on the number given
// 0 , 1 , 2 , 3
Direction getDirectionOfShip(int directionNumber){
    switch (directionNumber) {
        case 0 : return Direction::north ;
        break;
        case 1 : return Direction::east ;
        break;
        case 2 : return Direction::south ;
        break;
        case 3 : return Direction::west ;
        break;
    default: return Direction::north ; // default value is North
    }
}

//THis method returns true , if one of the 4 ships already placed in the field
bool lookForExistenceOfShip(int shipNumber,vector<int>& shipNumbers){
    for(unsigned long int i = 0 ; i < shipNumbers.size();i++){
        if(shipNumbers.at(i)==shipNumber){
            return true ;
            break;
        }
    }
    return false ;
}


//adding random ships to m_ships array
void GameBoard::randomPlaceShips(){
    vector<Ship> myShips ;
    vector<int> shipNumbers = {} ;
    for(int k=0;k<4;k++){
        //Get a random number between 1 and 4 that refers to the type and length of the ship
        //get a random row number between 0-9
        //get a random col number between 0-9
        // get a random direction number : 0 vertical zp , 1 horizental right , 2 vertical down , 3 horizenatal left
        //check if the ship parts whithin the given direction is still on board
        //check if the ship parts within the given direction doesnt intersect with an other ship
        bool isOutOfBoard = true ;
        bool hasItersection = true ;
        int randomNumber = 0 ;
        int randomRow = 0 ;
        int randomCol = 0 ;
        int randomDirec = 0 ;
        string nameOfShip  ;
        int numberOfParts  ;
        do{
             randomNumber = generateRandom(1,4);
        }while(lookForExistenceOfShip(randomNumber,shipNumbers)==true);
        shipNumbers.push_back(randomNumber) ;
        do{
             randomRow = generateRandom(0,9);
             randomCol = generateRandom(0,9);
             randomDirec = generateRandom(0,3);
             nameOfShip = getNameOfShip(randomNumber) ;
             numberOfParts = getNumberOfParts(nameOfShip); // returns the number of the parts depends on  the name of the ship
            if(randomDirec==0 || randomDirec==2){
                if(checkPLacingVertically(randomRow,randomCol,randomDirec,numberOfParts,k,myShips)==false){
                    isOutOfBoard = true ;
                    hasItersection = true ;
                }else{
                    isOutOfBoard = false ;
                    hasItersection = false ;
                }
            }else{
                if(checkPlacingHorizentally(randomCol,randomRow,randomDirec,numberOfParts,k,myShips)==false){
                    isOutOfBoard = true ;
                    hasItersection = true ;
                }else{

                    isOutOfBoard = false ;
                    hasItersection = false ;
                }
            }

        }while(isOutOfBoard || hasItersection) ;

        //used an array for my 4 random ships just to save them in case needed
        myShips.push_back(Ship(randomRow,randomCol,numberOfParts,getDirectionOfShip(randomDirec)) );
        //placing my 4 random ships in the m_ships array
        m_ships.at(k) = Ship(randomRow,randomCol,numberOfParts,getDirectionOfShip(randomDirec)) ;
    }
}



//check if a player lost the game -> all his ships are sunk
bool GameBoard::allShipsSunk(){
    int NumSunkShip = 0 ;
    for(unsigned long int  i=0;i<10;i++){
        if(GameBoard::m_ships[i].isSunk()){
            NumSunkShip++ ;
        }
    }
    return NumSunkShip == 5 ;
}

