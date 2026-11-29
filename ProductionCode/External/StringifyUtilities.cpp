//
//  StringifyUtilities.cpp
//  Chess
//
//  Created by Trevor Phillips on 2026-01-21.
//

#include "StringifyUtilities.hpp"
#include "ChessSquare.hpp"

std::string Chess::toString(PieceType type)
{
    switch (type)
    {
        case PieceType::PAWN:
        {
            return "Pawn";
        }
        case PieceType::BISHOP:
        {
            return "Bishop";
        }
        case PieceType::KNIGHT:
        {
            return "Knight";
        }
        case PieceType::ROOK:
        {
            return "Rook";
        }
        case PieceType::QUEEN:
        {
            return "Queen";
        }
        case PieceType::KING:
        {
            return "King";
        }
        default:
        {
            break;
        }
    }
    return "Invalid Piece Type";
}

std::string Chess::toString(const ChessSquare& square)
{
    char fileChar = '\0';
    unsigned int rankInt = 0;
    switch(square.file())
    {
        case File::A:
            fileChar = 'a';
            break;
        case File::B:
            fileChar = 'b';
            break;
        case File::C:
            fileChar = 'c';
            break;
        case File::D:
            fileChar = 'd';
            break;
        case File::E:
            fileChar = 'e';
            break;
        case File::F:
            fileChar = 'f';
            break;
        case File::G:
            fileChar = 'g';
            break;
        case File::H:
            fileChar = 'h';
            break;
    }

    switch(square.rank())
    {
        case Rank::R1:
            rankInt = 1;
            break;
        case Rank::R2:
            rankInt = 2;
            break;
        case Rank::R3:
            rankInt = 3;
            break;
        case Rank::R4:
            rankInt = 4;
            break;
        case Rank::R5:
            rankInt = 5;
            break;
        case Rank::R6:
            rankInt = 6;
            break;
        case Rank::R7:
            rankInt = 7;
            break;
        case Rank::R8:
            rankInt = 8;
            break;
    }
    
    std::string stringSquare;
    char resultString[3];
    snprintf(resultString, 3, "%c%u", fileChar, rankInt);
    resultString[2] = '\0';
    stringSquare = resultString;
    return stringSquare;
}
