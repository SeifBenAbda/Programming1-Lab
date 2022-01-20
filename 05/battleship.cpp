#include "battleship.h"
#include<iostream>
using namespace std ;
Battleship::Battleship(const std::string &player1Name, const std::string &player2Name) : m_players({player1Name,player2Name})
{
}

void Battleship::play()
{
    GameBoard p1Board;
    GameBoard p2Board;

    srand(time(0));
    int toss;
    toss = (rand() % 11)+0; // Toss between 0-10 0-5 -> Player 1 starts : 6-10 ->Player 2 starts


    int roundNumber = 0;
    bool player1Turn = false, player2Turn = false;
    bool hasWon = false;

    if(toss>=5)
        player1Turn = true;
    else
        player2Turn = true;

    int row, col;


    do{

        if(roundNumber == 0)
        {
            p1Board.randomPlaceShips();
            m_boards.at(0) = p1Board;
            p2Board.randomPlaceShips();
            m_boards.at(1) = p2Board;
        }

        roundNumber++;

        if(player1Turn)
        {
            cout << "----Game Board-----" << endl;
            m_boards.at(0).printBoard();
            cout << endl;
            cout << "----Cheat Sheet----" << endl;
            m_boards.at(0).printEnemyBoard();
            cout << endl;
            cout << "Player Turn is : " << m_players.at(0).getName() << endl;
        } else
        {
            cout << "----Game Board-----" << endl;
            m_boards.at(1).printBoard();
            cout << endl;
            cout << "----Cheat Sheet----" << endl;
            m_boards.at(1).printEnemyBoard();
            cout << endl;
            cout << "Player Turn is : " << m_players.at(1).getName() << endl;
        }



        do{
            cout << "----Choose where to hit the Enemey------- " << endl;
            cout << "Row: ";
            cin >> row;
            cout << "Col: ";
            cin >> col;
            if(!((row >= 0 && row < 10) && (col >= 0 && col < 10)))
                cout << "Row and COl must be between 0 and 9 !" << endl;
        }while(!((row >= 0 && row < 10) && (col >= 0 && col < 10)));

        if(player1Turn)
        {
            m_boards.at(1).hit(row,col);

            if(m_boards.at(1).hit(row,col))
                cout << "Nice you hitted an enemy shiff" << endl;
            else
                cout << "No shiff has been hitten .." << endl;

            m_boards.at(0).mark(row,col,m_boards.at(1).hit(row,col));

            if(m_boards.at(1).allShipsSunk())
            {
                cout << "Player  " << m_players.at(0).getName() << "won the game !" << endl;
                m_players.at(0).addGameWon();
                m_players.at(1).getGamesLost();
                hasWon = true;
            }
        }

        if(player2Turn)
        {
            m_boards.at(0).hit(row,col);

            if(m_boards.at(0).hit(row,col))
                cout << "Nice you hitted an enemy shiff" << endl;
            else
                cout << "No shiff has been hitten .." << endl;

            m_boards.at(1).mark(row,col,m_boards.at(0).hit(row,col));

            if(m_boards.at(0).allShipsSunk())
            {
                cout << "Player  " << m_players.at(1).getName() << "won the game !" << endl;
                m_players.at(1).addGameWon();
                m_players.at(0).getGamesLost();
                hasWon = true;
            }
        }

        player1Turn = !player1Turn;
        player2Turn = !player2Turn;


    }while(hasWon == false);

}
