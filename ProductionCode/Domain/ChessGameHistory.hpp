//
//  ChessGameHistory.hpp
//  Chess
//
//  Created by Trevor Phillips on 2025-03-23.
//

#include "ChessPieceType.hpp"
#include "ChessSquare.hpp"
#include <expected>
#include <list>

class InternalChessMove;

class ChessGameHistory
{
public:
    ChessGameHistory();
    ~ChessGameHistory();
    
    void recordMove(const InternalChessMove& move);
    
    std::expected<ChessSquare, Chess::SquareLookupError> mostRecentMoveStartingSquare() const;
    std::expected<ChessSquare, Chess::SquareLookupError> mostRecentMoveEndingSquare() const;
    Chess::PieceType mostRecentMovedPiece() const;
    
private:
    std::list<InternalChessMove> internalMoveHistory_;
};
