#include "battleship.h"
#include <iostream>
#include <string>
enum Players{
   PLAYER1,
   PLAYER2
};


Battleship::Battleship(const string& player1Name, const string& player2Name):m_players({Player(player1Name),Player(player2Name)})
{

}

void player_X_playing(array<GameBoard,2> m_boards, int playerNumber){
    //Get the string value of the active and non-active players
    string activePlayer = std::to_string(playerNumber) ;
    string nonActivePlayer = playerNumber==1?"2":"1" ;

    //Printing active player board and his/her enemy cheat sheet

    std::cout<<"Player  "+activePlayer+" is Active | His/Her Board : "<<std::endl ;
    m_boards[activePlayer=="1"?0:1].printBoard() ;
    std::cout<<std::endl;
    std::cout<<"Player "+nonActivePlayer+" cheat Sheet : "<<std::endl ;
    m_boards[activePlayer=="1"?1:0].printEnemyBoard() ;

    //Ask PLayer X to make a Shoot and call Hit method on the enemys board :
    int choosen_Row = 0 ;
    int choosen_Col = 0 ;
    //Choose which row to shoot from Player X
    std::cout<<"Player "+activePlayer+" Shoot Row Number : " ;
    std::cin>>choosen_Row ;
    std::cout<<std::endl;

    //Choose which col to shoot from Player X
    std::cout<<"Player "+activePlayer+" Shoot Col Number : " ;
    std::cin>>choosen_Col;
    std::cout<<std::endl;

    //Try to hit enemy's board on the choosen row, col
    bool was_A_Hit = m_boards[activePlayer=="1"?1:0].hit(choosen_Row,choosen_Col) ;

    //Inform the Player X if it was a hit or not
    if(was_A_Hit){
        std::cout<<"Player "+activePlayer+" Nice your try to hit enemy's ship was succefull !"<<std::endl ;
        m_boards[activePlayer=="1"?1:0].mark(choosen_Row,choosen_Col,true) ;
    }else{
        std::cout<<"Player "+activePlayer+" Unfortunately your try to hit enemy's ship wasn't succefull !"<<std::endl ;
    }
}



//first player always starts the game :
//Ap -> "Active Player"
Players Ap = PLAYER1 ;
void Battleship::play(){
    //Initializing both Boards for both Players
    GameBoard p1_GameBoard = GameBoard();
    GameBoard p2_GameBoard = GameBoard() ;
    m_boards[0] = p1_GameBoard ;
    m_boards[1] = p2_GameBoard ;
    //Placing random ships for PLayer 1
    m_boards[0].GameBoard::randomPlaceShips() ;
    //Placing random ships for player 2
    m_boards[1].GameBoard::randomPlaceShips() ;
    //Overwriting both boards in m_boards array




    //The loop
    //We continue playing until one of the player lose -> his/her ships are all sunk
    //We will play at least one round -> use of do while loop
    do{
        //Print Player Board
           player_X_playing(m_boards,Ap==PLAYER1?1:2);
           Ap = Ap==PLAYER1?PLAYER2:PLAYER1 ;
    }while(m_boards[0].allShipsSunk() || m_boards[1].allShipsSunk()) ;


    //END OF THE GAME PRINTING WINNER ON SCREEN
    if(m_boards[0].allShipsSunk()){
        std::cout<<"Player 2 won the game ! "<<std::endl ;
    }else{
         std::cout<<"Player 1 won the game ! "<<std::endl ;
    }



}
