//
//  King.cpp
//  Chess
//
//  Created by Trevor Phillips on 2025-02-23.
//

#include "King.hpp"
#include "ChessPathCalculators.hpp"

using namespace Chess;
using namespace std;

King::King(PieceAffiliation affiliation)
: affiliation_(affiliation)
{
    vector<File> allFilesToMove = allFiles();
    vector<Rank> allRanksToMove = allRanks();
    for (auto startingFileIterator = allFilesToMove.begin(); startingFileIterator != allFilesToMove.end(); ++startingFileIterator)
    {
        for (auto startingRankIterator = allRanksToMove.begin(); startingRankIterator != allRanksToMove.end(); ++startingRankIterator)
        {
            emptyBoardMoves_[ChessSquare(*startingFileIterator, *startingRankIterator)] =
                populateAllAdjacentSquaresFromStartLocation(*startingFileIterator, *startingRankIterator);
        }
    }
}

King::~King()
{
    
}

ExtendedSet<ChessSquare> King::potentialEmptyBoardMovesFrom(const ChessSquare &startingSquare) const
{
    if (emptyBoardMoves_.find(startingSquare) != emptyBoardMoves_.end())
    {
        return emptyBoardMoves_.at(startingSquare);
    }
    
    return ExtendedSet<ChessSquare>();
}

ExtendedSet<ChessSquare> King::potentialCaptureMovesFrom(const ChessSquare &startingSquare) const
{
    return potentialEmptyBoardMovesFrom(startingSquare);
}

ExtendedSet<ChessSquare> King::potentialEmptyOrCaptureMovesFrom(const ChessSquare &startingSquare) const
{
    return potentialEmptyBoardMovesFrom(startingSquare);
}

PieceAffiliation King::affiliation() const
{
    return affiliation_;
}

PieceType King::pieceType() const
{
    return PieceType::KING;
}

bool King::pieceCanJumpOtherPieces() const
{
    return false;
}

