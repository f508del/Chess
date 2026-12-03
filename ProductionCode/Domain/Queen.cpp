//
//  Queen.cpp
//  Chess
//
//  Created by Trevor Phillips on 2025-02-22.
//

#include "Queen.hpp"

#include "ChessPathCalculators.hpp"

using namespace Chess;

Queen::Queen(PieceAffiliation affiliation)
: affiliation_(affiliation)
{
    std::vector<File> allFilesToMove = allFiles();
    for (auto startingFileIterator = allFilesToMove.begin(); startingFileIterator != allFilesToMove.end(); ++startingFileIterator)
    {
        std::vector<Rank> allRanksToMove = allRanks();
        for (auto startingRankIterator = allRanksToMove.begin(); startingRankIterator != allRanksToMove.end(); ++startingRankIterator)
        {
            ExtendedSet<ChessSquare> moves = populateEmptyBoardDiagonalsFromStartLocation(*startingFileIterator, *startingRankIterator);
            moves.merge(populateEmptyBoardCardinalsFromStartLocation(*startingFileIterator, *startingRankIterator));
            emptyBoardMoves_[ChessSquare(*startingFileIterator, *startingRankIterator)] = moves;
        }
    }
}

Queen::~Queen()
{
    
}

ExtendedSet<ChessSquare> Queen::potentialEmptyBoardMovesFrom(const ChessSquare &startingSquare) const
{
    if (emptyBoardMoves_.find(startingSquare) != emptyBoardMoves_.end())
    {
        return emptyBoardMoves_.at(startingSquare);
    }
    
    return ExtendedSet<ChessSquare>();
}

ExtendedSet<ChessSquare> Queen::potentialCaptureMovesFrom(const ChessSquare &startingSquare) const
{
    return potentialEmptyBoardMovesFrom(startingSquare);
}

ExtendedSet<ChessSquare> Queen::potentialEmptyOrCaptureMovesFrom(const ChessSquare &startingSquare) const
{
    return potentialEmptyBoardMovesFrom(startingSquare);
}

PieceAffiliation Queen::affiliation() const
{
    return affiliation_;
}

PieceType Queen::pieceType() const
{
    return PieceType::QUEEN;
}

bool Queen::pieceCanJumpOtherPieces() const
{
    return false;
}
