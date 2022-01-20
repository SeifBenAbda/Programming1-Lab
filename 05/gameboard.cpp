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


void addShipsToBoard(array<Ship,10> &ships){
   for(int i=0;i<10;i++){
      for(int k=0;k<10;k++){
          for(int f=0;f<10;f++){
              if(ships[i].hasPartIn(k,f)){
//                  //row of my ship

//                  cout<<"ROW : "<<k<<endl ;
//                  cout<<"COl : "<<f<<endl ;
//                  cout<<"-----------"<<endl ;
                  if(ships[i].isSunk()){
                      myboard[k][f] = 'S' ;
                  }
                  if(ships[i].getPartIn(k,f).isDamaged()){
                      myboard[k][f] = 'X' ;
                  }else{
                      myboard[k][f] = to_string(i) ;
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
    for(int i=0 ; i<10;i++){
        for(int j=0 ; j<10;j++){
            cout<<m_enemyBoard[i][j]<<" " ;
        }
        cout<<endl ;
    }
}

bool GameBoard::hit(int row, int col){
    for(unsigned int sIndex=0;sIndex<m_ships.size();sIndex++){
        if(m_ships[sIndex].hasPartIn(row,col)){
            //update status of the hitted part in the hitted ship to 1
             m_ships[sIndex].getPartIn(row,col).setDamaged() ;
            return true ;
        }
    }
    return false ;
}

void GameBoard::mark(int row, int col, bool wasHit){
    if(wasHit){

        m_enemyBoard[row][col] = 'X' ;
    }else{
        //NOT A HIT
        m_enemyBoard[row][col] = 'O' ;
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
bool hasIntersection_Vertic(int k ,vector<Ship> & myShips, int numberOfParts ,int randomRow , int randomCol,int randomDirec){
    int lastFieldRow = 0 ;
    if(k==0){
        return false ;
    }else{
        for(int sIndex=k-1;sIndex==0;sIndex--){
            Ship s = myShips[sIndex] ;
            //check the field of start of my ship + number of parts -> last field that may contain my ship that need to be placed
            if(randomDirec==0){
                 lastFieldRow = randomRow ;
            }else{
                 lastFieldRow = randomRow+numberOfParts;
            }
            if(s.hasPartIn(lastFieldRow,randomCol) || s.hasPartIn(randomRow,randomCol)){
                // this means that the last field already contains one other ship elements
                //or
                // first field of our ship is already token from an other ship
                return true ;
            }else{
                // check in between fields -> in case there is a ship in between begin and end placed horizentally
                int start  ;
                int end ;
                if(randomDirec==0){
                    start = (randomRow-numberOfParts)+2 ;
                    end = randomRow-1 ;
                }else{
                    start = randomRow+1 ;
                    end = (randomRow+numberOfParts)-2 ; ;
                }
                // check in between fields -> in case there is a ship in between begin and end placed horizentally
                for(int f = start ; f<end;f++){
                    //once we find an element of a pervious ship in the specified field , its over we can't place our ship on these fields
                    if(s.hasPartIn(randomRow,f)){
                        return true ;
                    }
                }
            }

        }
        return false ;
    }
}

//check if there in an Intersection with previous placed ships horizentally
bool hasIntersection_Horiz(int k ,vector<Ship> & myShips, int numberOfParts ,int randomRow , int randomCol , int randomDirec){
    int lastFieldCol = 0  ;
    if(k==0){
        return false ;
    }else{
        for(int sIndex=k-1;sIndex==0;sIndex--){
            Ship s = myShips[sIndex] ;
            //check the field of start of my ship + number of parts -> last field that may contain my ship that need to be placed
            //if randomDIrec == 1  ,then randomCol+numberOfParts is the last fieldCOl (going to right)
            if(randomDirec==1){
                 lastFieldCol = randomCol+numberOfParts ;
            }else{
                 lastFieldCol = randomCol;
            }
            //if randomDIrec == 3 , the randomCol is the last col at the same time (going to left)
            if(s.hasPartIn(randomRow,lastFieldCol) || s.hasPartIn(randomRow,randomCol)){
                // this means that the last field already contains one other ship elements
                //or
                // first field of our ship is already token from an other ship
                return true ;
            }else{
                int start  ;
                int end ;
                if(randomDirec==1){
                    start = randomCol+1 ;
                    end = randomCol+numberOfParts ;
                }else{
                    start = randomCol-numberOfParts ;
                    end = randomCol-1 ;
                }
                // check in between fields -> in case there is a ship in between begin and end placed horizentally
                for(int f = start ; f<end;f++){
                    //once we find an element of a pervious ship in the specified field , its over we can't place our ship on these fields
                    if(s.hasPartIn(randomRow,f)){
                        return true ;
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
    bool imOutDown = randomRow+numberOfParts>8 ;

    //we check if the ship may go out of the field depending of the direction .
    bool check_Out_from_Direction = randomDirec==0?imOutUp:imOutDown ;

    //check if we are placing the first Ship
    if( check_Out_from_Direction==true || hasIntersection_Vertic(k,arr,numberOfParts,randomRow,randomCol,randomDirec)==true){
           return false ;
    }
    return true ;
}

//check if we are out of the gameboard horizentally and if there is an Intersection horizentally
bool checkPlacingHorizentally(int randomCol,int randomRow,int randomDirec,int numberOfParts,int k , vector<Ship>& arr){
    bool imOutLeft = randomCol-numberOfParts<0 ;
    bool imOutRight= randomCol+numberOfParts>8 ;

    //we check if the ship may go out of the field depending of the direction .
    bool check_Out_from_Direction = randomDirec==1?imOutRight:imOutLeft ;

    //check if we are placing the first Ship
    if( check_Out_from_Direction==true || hasIntersection_Horiz(k,arr,numberOfParts,randomRow,randomCol,randomDirec)==true){
           return false ;
    }
    return true ;
}

//returns the number of parts of the random ship depending of her name
int getNumberOfParts(string &nameOfShip){
   if(nameOfShip=="Dreadnought"){
       return 5;
   }
   else if(nameOfShip=="Cruisers"){
        return 4;
   }
   else if(nameOfShip=="Destroyers"){
        return 3;
   }
   else{
        return 2;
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
        }
    }
    return false ;
}

void goPrintShipNumbers(vector<int> &shipNumbers){
    cout<<"Printing ship numbers vector : "<<endl ;
    for(long unsigned int i = 0 ; i < shipNumbers.size() ; i++){
        cout<<shipNumbers.at(i)<<endl ;
    }
}





//PLACE RANDOM SHIPS FROM ZERO TO HERE
// - The 'Dreadnought' has 5 parts * 1
//*   - A 'Cruiser' has 4 parts * 2
//*   - A 'Destroyer' has 3 parts * 3
//*   - A 'Submarine' has 2 parts * 4


//---------- FIRST TIME-----------------------//
//get a random number between 1-4  -> get the name of the ship
// get how many parts of that ship -> get the ocuurence of that ship on the board
//place ship x times in different locations on the board



//---------- X TIMES-----------------------//
//get a random number between 1-4  -> get the name of the ship
// get how many parts of that ship -> get the ocuurence of that ship on the board
//place ship x times in different locations on the board

int getOccurenceOfShip(int randomShipNumber){
    switch(randomShipNumber){
        case 1: return 1;
        break;
        case 2:return 2;
        break;
        case 3:return 3;
        break;
        case 4:return 4;
        break;
    default : return -1 ;
    }
}





//-------------------------------------------------------------------------------------------------//

bool alreadyExistXTimes(int randomShipNUmber,vector<int>& shipNumbersAdded,int occurenceShip){
    if(shipNumbersAdded.size()==0){
        return false ;
    }else {
        int foundTime = 0 ;
        for(unsigned long int i = 0 ; i< shipNumbersAdded.size();i++){
            if(shipNumbersAdded.at(i)==randomShipNUmber){
                foundTime++ ;
            }
        }
        return foundTime==occurenceShip ;
    }
}

bool checkIntersection(Ship theShip,int randomRow,int randomCol){
    for(int i= 0 ; i<10;i++){
        for(int j=0;j<10;j++){
            if(theShip.hasPartIn(i,j)){
                if(randomRow==theShip.getPartIn(i,j).getRow() && randomCol==theShip.getPartIn(i,j).getCol()){
                    return true ;
                }
            }
        }
    }
    return false;
}


bool isOutOfField(int randomRow , int randomCol , int randomDirection , int randomShipPartsLength ){

    bool outOfField = false ;

    //Check if the ships can go out of the gameboard field depends on the DIrection
        //* Direction Up or Down
            if(randomDirection==0){
                //-- Checking Ships going UP
                outOfField = (randomRow-randomShipPartsLength)<0 ;
            }
            if(randomDirection==2){
                //-- Checking Ships going DOWN
                outOfField = (randomRow+randomShipPartsLength)>9 ;
            }
        //*Direction Right or Left
            if(randomDirection==1){
                //-- Checking Ships going RIGHT
                outOfField = (randomCol+randomShipPartsLength)>9 ;
            }
            if(randomDirection==3){
                //-- Checking Ships going LEFT
                outOfField = (randomCol-randomShipPartsLength)<0 ;
            }
   return outOfField ;
}


Ship addRandomShipToBoard(int randomShipPartsLength,array<Ship,10> myAddedShips){
    bool isOutOfFieldx = false ;
    int hasIntersection = 0 ;
    int randomRow = 0 ;
    int randomCol = 0 ;
    int randomDirection = 0 ;


    int start = 0 ;
    int end = 0 ;


     do{



        hasIntersection = 0 ;
        //get randomRow
           randomRow = generateRandom(1,9) ;
        //get randomCol
           randomCol = generateRandom(1,9) ;
        //get randomDirection
           randomDirection = generateRandom(0,3) ;
        //checking validity of the new Ship according to previous setted ships
           //isValid(randomRow,randomCol,randomDirection,randomShipPartsLength,myAddedShips) ; // checks the validity of the placement on Board
           isOutOfFieldx = isOutOfField(randomRow,randomCol,randomDirection,randomShipPartsLength) ;

        for(unsigned long int i = 0 ; i< myAddedShips.size();i++){
            //up
            if(randomDirection==0){
                start = randomRow-randomShipPartsLength ;
                end = randomRow ;
            }
            //down
                if(randomDirection==2){
                    start = randomRow ;
                    end = randomRow+randomShipPartsLength ;
                }

            //right
                if(randomDirection==1){
                    start = randomCol ;
                    end = randomCol+randomShipPartsLength ;

                }

            //left
                if(randomDirection==3){
                    start = randomCol-randomShipPartsLength ;
                    end = randomCol ;

                }

                for(unsigned long int i = 0 ; i<myAddedShips.size();i++){
                    for(int s=start;s<end;s++){

                            if(myAddedShips[i].hasPartIn(randomRow,s)){
                                hasIntersection = 1 ;
                            }

                            if(myAddedShips[i].hasPartIn(s,randomCol)){
                                hasIntersection = 1 ;
                            }

                    }
                }

        }


    }while(hasIntersection>0 || isOutOfFieldx==true) ;
    //add a new ship to myAddedShips Vector



    return Ship(randomRow,randomCol,randomShipPartsLength,getDirectionOfShip(randomDirection)) ;

}

//Global variable for myaddedShips so i can use it in both methods

void GameBoard::randomPlaceShips(){

    Ship myRandomShip ;
    //we will add 10 ships on the board
    vector<int> shipNumbersAdded = {} ;
    //vector<Ship> myAddedShips  ;
    int randomShipNumber = 0 ;
    int randomShipPartsLength = 0 ;
     string shipName  ;
     int occurenceShip = 0 ;
     int g = -1 ;
    do{

        do{
             randomShipNumber =generateRandom(1,4) ;
             shipName = getNameOfShip(randomShipNumber) ;
             occurenceShip = getOccurenceOfShip(randomShipNumber) ;
             randomShipPartsLength = getNumberOfParts(shipName) ;
        }while(alreadyExistXTimes(randomShipNumber,shipNumbersAdded,occurenceShip)==true) ;
         //add the ship n times to th vector shipNumbersAdded
        for(int f=0;f<occurenceShip;f++){
            shipNumbersAdded.push_back(randomShipNumber) ;
        }
        //we will add x ships of type y
        for(int k=0 ; k<occurenceShip;k++){
             g = g+1 ;
            myRandomShip=  addRandomShipToBoard(randomShipPartsLength,m_ships) ;

            m_ships.at(g) = myRandomShip ;


        }


    }while(g<9) ;




}





//check if a player lost the game -> all his ships are sunk
bool GameBoard::allShipsSunk(){
    int NumSunkShip = 0 ;
    for(int  i=0;i<10;i++){
        if(m_ships[i].isSunk()==true && m_ships[i].isDamaged()){
            NumSunkShip++ ;
        }
    }
    cout<<"Number Sunk SHip : "<<NumSunkShip<<endl ;
    return NumSunkShip == 4 ;
}

