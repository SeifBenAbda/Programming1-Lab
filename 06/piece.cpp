#include "piece.h"

Piece::Piece(const std::string &displayString, Color color) : displayString(displayString), color(color)
{

}

bool Piece::isWhite() const
{
    return color == Color::White;
}

bool Piece::isBlack() const
{
    return color == Color::Black;
}

bool Piece::isEmpty() const
{
    return color == Color::Empty;
}

std::string Piece::toString() const
{
    return displayString;
}

bool Piece::isMovePossible(const Board& b, const Board::Move& m)
{
    return true;
}

Color Piece::getColor()
{
    return color;
}
