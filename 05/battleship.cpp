#include "battleship.h"
#include<iostream>
using namespace std ;
Battleship::Battleship(const std::string &player1Name, const std::string &player2Name) : m_players({player1Name,player2Name})
{
}

void Battleship::play()
{
    GameBoard g1;
    GameBoard g2;

    srand(time(0));
    int toss;
    toss = (rand() % 11)+0;

    bool player1Turn = false, player2Turn = false;
    bool hasWon = false;

    if(toss>=5)
        player1Turn = true;
    else
        player2Turn = true;

    int row, col;
    int runde = 0;

    do{

        if(runde == 0)
        {
            g1.randomPlaceShips();
            m_boards.at(0) = g1;
            g2.randomPlaceShips();
            g2.randomPlaceShips();
            m_boards.at(1) = g2;
        }

        runde++;

        if(player1Turn)
        {
            cout << "Spielbrett: " << endl;
            m_boards.at(0).printBoard();
            cout << endl;
            cout << "Schmierzettel: " << endl;
            m_boards.at(0).printEnemyBoard();
            cout << endl;
            cout << "Spielzug des Spielers " << m_players.at(0).getName() << endl;
        } else
        {
            cout << "Spielbrett: " << endl;
            m_boards.at(1).printBoard();
            cout << endl;
            cout << "Schmierzettel: " << endl;
            m_boards.at(1).printEnemyBoard();
            cout << endl;
            cout << "Spielzug des Spielers " << m_players.at(1).getName() << endl;
        }



        do{
            cout << "Geben Sie die Koordinaten ein, diese muessen zwischen 0-9 liegen." << endl;
            cout << "Row: ";
            cin >> row;
            cout << "Col: ";
            cin >> col;
            if(!((row >= 0 && row < 10) && (col >= 0 && col < 10)))
                cout << "Ihre Eingabe war nicht guelitg! " << endl;
        }while(!((row >= 0 && row < 10) && (col >= 0 && col < 10)));

        if(player1Turn)
        {
            m_boards.at(1).hit(row,col);

            if(m_boards.at(1).hit(row,col))
                cout << "Du hast ein Schiff getroffen!" << endl;
            else
                cout << "Du hast kein Schiff getroffen." << endl;

            m_boards.at(0).mark(row,col,m_boards.at(1).hit(row,col));

            if(m_boards.at(1).allShipsSunk())
            {
                cout << "Spieler " << m_players.at(0).getName() << "hat gewonnen!" << endl;
                m_players.at(0).addGameWon();
                m_players.at(1).getGamesLost();
                hasWon = true;
            }
        }

        if(player2Turn)
        {
            m_boards.at(0).hit(row,col);

            if(m_boards.at(0).hit(row,col))
                cout << "Du hast ein Schiff getroffen!" << endl;
            else
                cout << "Du hast kein Schiff getroffen." << endl;

            m_boards.at(1).mark(row,col,m_boards.at(0).hit(row,col));

            if(m_boards.at(0).allShipsSunk())
            {
                cout << "Spieler " << m_players.at(1).getName() << "hat gewonnen!" << endl;
                m_players.at(1).addGameWon();
                m_players.at(0).getGamesLost();
                hasWon = true;
            }
        }

        player1Turn = !player1Turn;
        player2Turn = !player2Turn;


    }while(hasWon == false);

}
