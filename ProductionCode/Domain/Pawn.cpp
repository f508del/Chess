//
//  Pawn.cpp
//  Chess
//
//  Created by Trevor Phillips on 2021-04-04.
//
//

#include "Pawn.hpp"
#include <algorithm>
#include <iterator>

using namespace Chess;
using namespace std;

Pawn::Pawn(PieceAffiliation affiliation)
: affiliation_(affiliation)
{
    if (Chess::PieceAffiliation::WHITE_PIECE == affiliation)
    {
        std::vector<File> allFilesToMove = allFiles();
        for (auto fileIterator = allFilesToMove.begin(); fileIterator != allFilesToMove.end(); ++fileIterator)
        {
            ExtendedSet<ChessSquare> moves;
            moves.insert(ChessSquare(*fileIterator, Rank::R3));
            moves.insert(ChessSquare(*fileIterator, Rank::R4));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R2)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R4));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R3)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R5));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R4)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R6));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R5)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R7));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R6)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R8));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R7)] = moves;
        }
    }
    else // Black pawn:
    {
        std::vector<File> allFilesToMove = Chess::allFiles();
        for (auto fileIterator = allFilesToMove.begin(); fileIterator != allFilesToMove.end(); ++fileIterator)
        {
            ExtendedSet<ChessSquare> moves;
            moves.insert(ChessSquare(*fileIterator, Rank::R5));
            moves.insert(ChessSquare(*fileIterator, Rank::R6));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R7)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R5));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R6)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R4));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R5)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R3));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R4)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R2));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R3)] = moves;
            
            moves.clear();
            moves.insert(ChessSquare(*fileIterator, Rank::R1));
            emptyBoardMoves_[ChessSquare(*fileIterator, Rank::R2)] = moves;
        }
    }
    
    // Capture moves
    vector<Rank> allValidStartingPawnRanks = allRanksIncreasingGreaterThan(Rank::R1);
    allValidStartingPawnRanks.pop_back(); // to remove rank 8
    
    vector<Rank> validTargetRanks;
    if (PieceAffiliation::WHITE_PIECE == affiliation_)
    {
        validTargetRanks = allRanksIncreasingGreaterThan(Rank::R2);
    }
    else
    {
        validTargetRanks = allRanks();
        validTargetRanks.pop_back();
        validTargetRanks.pop_back();// black pawns can only capture ranks 1-6
    }
    
    auto targetRankIterator = validTargetRanks.begin();
    
    for (auto startRankIterator = allValidStartingPawnRanks.begin(); startRankIterator != allValidStartingPawnRanks.end(); startRankIterator++)
    {
        if (targetRankIterator == validTargetRanks.end())
        {
            break;
        }
        
        ExtendedSet<ChessSquare> moves;
        moves.insert(ChessSquare(File::B, *targetRankIterator));
        captureMoves_[ChessSquare(File::A, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::A, *targetRankIterator));
        moves.insert(ChessSquare(File::C, *targetRankIterator));
        captureMoves_[ChessSquare(File::B, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::B, *targetRankIterator));
        moves.insert(ChessSquare(File::D, *targetRankIterator));
        captureMoves_[ChessSquare(File::C, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::C, *targetRankIterator));
        moves.insert(ChessSquare(File::E, *targetRankIterator));
        captureMoves_[ChessSquare(File::D, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::D, *targetRankIterator));
        moves.insert(ChessSquare(File::F, *targetRankIterator));
        captureMoves_[ChessSquare(File::E, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::E, *targetRankIterator));
        moves.insert(ChessSquare(File::G, *targetRankIterator));
        captureMoves_[ChessSquare(File::F, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::F, *targetRankIterator));
        moves.insert(ChessSquare(File::H, *targetRankIterator));
        captureMoves_[ChessSquare(File::G, *startRankIterator)] = moves;
        
        moves.clear();
        moves.insert(ChessSquare(File::G, *targetRankIterator));
        captureMoves_[ChessSquare(File::H, *startRankIterator)] = moves;
        
        targetRankIterator++;
    }
}

Pawn::~Pawn()
{
}

ExtendedSet<ChessSquare> Pawn::potentialEmptyBoardMovesFrom(const ChessSquare& startingSquare) const
{
    if (emptyBoardMoves_.find(startingSquare) != emptyBoardMoves_.end())
    {
        return emptyBoardMoves_.at(startingSquare);
    }
    return ExtendedSet<ChessSquare>();
}

ExtendedSet<ChessSquare> Pawn::potentialCaptureMovesFrom(const ChessSquare& startingSquare) const
{
    if (captureMoves_.find(startingSquare) != captureMoves_.end())
    {
        return captureMoves_.at(startingSquare);
    }
    return ExtendedSet<ChessSquare>();
}

ExtendedSet<ChessSquare> Pawn::potentialEmptyOrCaptureMovesFrom(const ChessSquare &startingSquare) const
{
    ExtendedSet<ChessSquare> nonCaptureMoves = potentialEmptyBoardMovesFrom(startingSquare);
    ExtendedSet<ChessSquare> captureMoves =  potentialCaptureMovesFrom(startingSquare);
    ExtendedSet<ChessSquare> currentPiecePotentialMoves;
    std::set_union(nonCaptureMoves.begin(), nonCaptureMoves.end(), captureMoves.begin(), captureMoves.end(), std::inserter(currentPiecePotentialMoves, currentPiecePotentialMoves.begin()));
    return currentPiecePotentialMoves;
}

PieceAffiliation Pawn::affiliation() const
{
   return affiliation_;
}

PieceType Pawn::pieceType() const
{
    return PieceType::PAWN;
}

bool Pawn::pieceCanJumpOtherPieces() const
{
    return false;
}
