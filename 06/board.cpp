#include "board.h"
#include "rook.h"
#include "king.h"
#include "queen.h"
#include "knight.h"
#include "pawn.h"
#include "bishop.h"
#include <iostream>
#include <iomanip>

Board::Board()
{
    for(std::size_t y=0; y<m_board.size(); y++)
    {
        for(std::size_t x=0; x<m_board.size(); x++)
        {
            if(y == 7)
            {
                if(x == 0 || x == 7)
                    m_board.at(y).at(x) = new Rook("b_Rook",Color::Black);
                else if(x == 1 || x == 6)
                    m_board.at(y).at(x) = new Knight("b_Kght",Color::Black);
                else if(x == 2 || x == 5)
                    m_board.at(y).at(x) = new Bishop("b_Bshp",Color::Black);
                else if(x == 3)
                    m_board.at(y).at(x) = new Queen("b_Quen",Color::Black);
                else if(x == 4)
                    m_board.at(y).at(x) = new King("b_King",Color::Black);
            }

            else if(y == 6)
                m_board.at(y).at(x) = new Pawn("b_Pawn",Color::Black);
            else if(y == 1)
                m_board.at(y).at(x) = new Pawn("w_Pawn",Color::White);

            else if(y == 0)
            {
                if(x == 0 || x == 7)
                    m_board.at(y).at(x) = new Rook("w_Rook",Color::White);
                else if(x == 1 || x == 6)
                    m_board.at(y).at(x) = new Knight("w_Kght",Color::White);
                else if(x == 2 || x == 5)
                    m_board.at(y).at(x) = new Bishop("w_Bshp",Color::White);
                else if(x == 3)
                    m_board.at(y).at(x) = new Queen("w_Quen",Color::White);
                else if(x == 4)
                    m_board.at(y).at(x) = new King("w_King", Color::White);
            }
            else
                m_board.at(y).at(x) = new Piece("------",Color::Empty);
        }
    }
}

void Board::printBoard()
{
      //starting with letter 'a' until the letter 'h'
       char alphabet = 'a';

      //printing the decoration alphabets of the board
       do{
           if(alphabet == 'a')
               std::cout << std::setw(6) << alphabet;
           else
               std::cout << std::setw(7) << alphabet;
           alphabet++;
       }while(alphabet <= 'h');

       std::cout << std::endl;


    int index = 1;
    for(std::size_t y=0; y<m_board.size(); y++)
    {
        std::cout << index << " ";
        for(std::size_t x=0; x<m_board.size(); x++)
        {
            std::cout << m_board.at(y).at(x)->toString() << " ";
        }
        std::cout << index << " ";
        index++;
        std::cout << std::endl;
    }

    alphabet = 'a';

    do{
        if(alphabet == 'a')
            std::cout << std::setw(6) << alphabet;
        else
            std::cout << std::setw(7) << alphabet;
        alphabet++;
    }while(alphabet <= 'h');

    std::cout << std::endl;
}

void Board::play()
{
    printBoard();
    std::string entredValue;

    std::cout <<"Welcome to the Game ! "<< std::endl;
    std::cout << "Give a starting position for the game" << std::endl;
    std::cout << "the correct format should be like : 'a2 a4' or 'a2-a4'" << std::endl;

    bool player1Turn = true;
    Move m;
    bool hasWon = false;

    do
    {
        bool inBoard = false;

        if(player1Turn)
            std::cout << "Player 1: ";
        else
            std::cout << "PLayer 2: ";

        getline(std::cin,entredValue);
        if(entredValue == "quit")
            return;
        m.from.col = entredValue[0]-'a';
        m.from.row = entredValue[1]-'1';
        m.to.col = entredValue[3]-'a';
        m.to.row = entredValue[4]-'1';



        if((m.from.col >= 0 && m.from.col <= 7) && (m.from.row >= 0 && m.from.row <= 7) && (m.to.col >= 0 && m.to.col <= 7) && (m.to.row >= 0 && m.to.row <= 7))
        {
            if(m_board.at(m.from.row).at(m.from.col)->getColor() != m_board.at(m.to.row).at(m.to.col)->getColor())
                {
                    if(!m_board.at(m.from.row).at(m.from.col)->isEmpty())
                    {
                        inBoard = true;
                    }

                }
        }

        if(inBoard)
        {
            if(player1Turn)
            {
                if(m_board.at(m.from.row).at(m.from.col)->isWhite())
                {

                    if(m_board.at(m.from.row).at(m.from.col)->isMovePossible(*this,m))
                    {
                        if(m_board.at(m.to.row).at(m.to.col)->toString() == "b_King")
                        {
                            hasWon = true;
                            std::cout <<"PLayer 2 won the game ! " << std::endl;
                        }
                        delete m_board.at(m.to.row).at(m.to.col);
                        m_board.at(m.to.row).at(m.to.col) = m_board.at(m.from.row).at(m.from.col);
                        m_board.at(m.from.row).at(m.from.col) = new Piece("------",Color::Empty);
                        player1Turn = !player1Turn;
                    }
                    else
                    {
                        std::cout << "Wrong moving considering the rules of moving in the game" << std::endl;
                        continue;
                    }
                }
                else
                {
                    std::cout << "PLayer 1 can only move white pieces on the board !" << std::endl;
                    continue;
                }

            }
            else
            {
                if(m_board.at(m.from.row).at(m.from.col)->isBlack())
                {
                    if(m_board.at(m.from.row).at(m.from.col)->isMovePossible(*this,m))
                    {
                        if(m_board.at(m.to.row).at(m.to.col)->toString() == "w_King")
                        {
                            hasWon = true;
                            std::cout << "PLayer 1 won the game !" << std::endl;
                        }
                        delete m_board.at(m.to.row).at(m.to.col);
                        m_board.at(m.to.row).at(m.to.col) = m_board.at(m.from.row).at(m.from.col);
                        m_board.at(m.from.row).at(m.from.col) = new Piece("------",Color::Empty);
                        player1Turn = !player1Turn;
                    }
                    else
                    {
                        std::cout << "Wrong moving considering the rules of moving in the game" << std::endl;
                        continue;
                    }
                }
                else
                {
                    std::cout << "PLayer 2 can only move black pieces on the board !" << std::endl;
                    continue;
                }
            }
        }
        else
        {
            std::cout << "Your entry is invalid " << std::endl;
        }
        std::cout << std::endl;
        printBoard();
    }while(!hasWon);
}

Board::Board(const Board &og)
{
    for(size_t i=0; i<m_board.size(); i++)
    {
        for(size_t j=0; j<m_board.size(); j++)
        {
            if(typeid(*og.m_board.at(i).at(j)) == typeid(Rook))
                m_board[i][j] = new Rook(og.m_board[i][j]->toString(),og.m_board[i][j]->getColor());
            else if(typeid(*og.m_board.at(i).at(j)) == typeid(Knight))
                m_board[i][j] = new Knight(og.m_board[i][j]->toString(),og.m_board[i][j]->getColor());
            else if(typeid(*og.m_board.at(i).at(j)) == typeid(Bishop))
                m_board[i][j] = new Bishop(og.m_board[i][j]->toString(),og.m_board[i][j]->getColor());
            else if(typeid(*og.m_board.at(i).at(j)) == typeid(Queen))
                m_board[i][j] = new Queen(og.m_board[i][j]->toString(),og.m_board[i][j]->getColor());
            else if(typeid(*og.m_board.at(i).at(j)) == typeid(King))
                m_board[i][j] = new King(og.m_board[i][j]->toString(),og.m_board[i][j]->getColor());
            else if(typeid(*og.m_board.at(i).at(j)) == typeid(Pawn))
                m_board[i][j] = new Pawn(og.m_board[i][j]->toString(),og.m_board[i][j]->getColor());
            else
                m_board[i][j] = new Piece(og.m_board[i][j]->toString(),Color::Empty);
        }
    }
}

Board::~Board()
{
    for(size_t row=0; row<m_board.size(); row++)
    {
        for(size_t col=0; col<m_board.size(); col++)
        {
            delete m_board.at(row).at(col);
        }
    }
}

int Board::size()
{
    return m_board.size();
}

Piece* Board::getPiece(int row, int col) const
{
    return m_board.at(row).at(col);
}
