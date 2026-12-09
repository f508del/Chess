//
//  ChessGameHistory.cpp
//  Chess
//
//  Created by Trevor Phillips on 2025-03-23.
//

#include "ChessGameHistory.hpp"
#include "InternalChessMove.hpp"

using namespace Chess;
using namespace std;

ChessGameHistory::ChessGameHistory()
{
    
}

ChessGameHistory::~ChessGameHistory()
{
    
}

void ChessGameHistory::recordMove(const InternalChessMove& move)
{
    internalMoveHistory_.push_back(move);
}

PieceType ChessGameHistory::mostRecentMovedPiece() const
{ 
    if (!internalMoveHistory_.empty())
    {
        return internalMoveHistory_.back().moveElements().front().type_;
    }
    return PieceType::NONE;
}

expected<ChessSquare, Chess::SquareLookupError> ChessGameHistory::mostRecentMoveStartingSquare() const
{
    if (!internalMoveHistory_.empty())
    {
        return internalMoveHistory_.back().moveElements().front().square_;
    }
    return unexpected(SquareLookupError::SQUARE_NOT_FOUND);
}

expected<ChessSquare, Chess::SquareLookupError> ChessGameHistory::mostRecentMoveEndingSquare() const
{
    if (!internalMoveHistory_.empty())
    {
        return internalMoveHistory_.back().moveElements().back().square_;
    }
    return unexpected(SquareLookupError::SQUARE_NOT_FOUND);
}

