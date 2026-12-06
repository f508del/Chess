//
//  ChessMoveDescriber.cpp
//  Chess
//
//  Created by Trevor Phillips on 2021-04-24.
//
//

#include "ChessMoveDescriber.hpp"
#include "ChessMoveElement.hpp"
#include "I_ChessPiece.hpp"
#include "StringifyUtilities.hpp"

using namespace Chess;
using namespace std;

ChessMoveDescriber::ChessMoveDescriber()
{
}

ChessMoveDescriber::~ChessMoveDescriber()
{
}

string ChessMoveDescriber::describeValidMove(const list<Chess::MoveElement>& moveElements)
{
    string output;
    if (moveElements.empty())
    {
        return output;
    }
    
    output.append("Moving ");
    PieceType instigatingPieceType = moveElements.front().type_;
    output.append(toString(instigatingPieceType));
    output.append(" ");
    
    ChessSquare startingSquare = moveElements.front().square_;
    expected<ChessSquare, Chess::SquareLookupError> potentialEndingSquare = destinationSquareOfInstigatingPiece(moveElements);
    if (!potentialEndingSquare.has_value())
    {
        return string("no move destination!");
    }
    ChessSquare endingSquare = *potentialEndingSquare;
    
    output.append(toString(startingSquare));
    output.append(toString(endingSquare));
    
    if (moveElements.size() == 3 && !(moveElements.back().square_ == endingSquare))
    {
        output.append(", which removes Pawn at ");
        output.append(toString(moveElements.back().square_));
        output.append(" by en passant");
    }
    
    if (moveElements.size() == 4)
    {
        output.append(", which also moves the rook ");
        output.append(toString((----moveElements.end())->square_));
        output.append(toString(moveElements.back().square_));
    }
    
    return output;
}

