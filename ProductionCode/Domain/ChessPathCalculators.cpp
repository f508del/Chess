//
//  ChessPathCalculators.cpp
//  Chess
//
//  Created by Trevor Phillips on 2026-12-02.
//

#include "ChessPathCalculators.hpp"
#include "ChessSquare.hpp"

using namespace std;

ExtendedSet<ChessSquare> Chess::populateEmptyBoardDiagonalsFromStartLocation(Chess::File startingFile, Chess::Rank startingRank)
{
    vector<Rank> ranksAboveStartingRank = allRanksIncreasingGreaterThan(startingRank);
    vector<Rank> ranksBelowStartingRank = allRanksDecreasingLessThan(startingRank);
    vector<File> filesAboveStartingFile = allFilesIncreasingGreaterThan(startingFile);
    vector<File> filesBelowStartingFile = allFilesDecreasingLessThan(startingFile);
    
    ExtendedSet<ChessSquare> possibleMoves;
    
    // increasing rank and file path:
    auto destinationRankIterator = ranksAboveStartingRank.begin();
    for (auto destinationFileIterator = filesAboveStartingFile.begin(); destinationFileIterator != filesAboveStartingFile.end(); ++destinationFileIterator)
    {
        if (destinationRankIterator == ranksAboveStartingRank.end())
        {
            break;
        }
        possibleMoves.insert(ChessSquare(*destinationFileIterator, *destinationRankIterator));
        destinationRankIterator++;
    }
    
    // increasing rank, and decreasing file path:
    destinationRankIterator = ranksAboveStartingRank.begin();
    for (auto destinationFileIterator = filesBelowStartingFile.begin(); destinationFileIterator != filesBelowStartingFile.end(); ++destinationFileIterator)
    {
        if (destinationRankIterator == ranksAboveStartingRank.end())
        {
            break;
        }
        possibleMoves.insert(ChessSquare(*destinationFileIterator, *destinationRankIterator));
        destinationRankIterator++;
    }
    
    // decreasing rank, and decreasing file path:
    destinationRankIterator = ranksBelowStartingRank.begin();
    for (auto destinationFileIterator = filesBelowStartingFile.begin(); destinationFileIterator != filesBelowStartingFile.end(); ++destinationFileIterator)
    {
        if (destinationRankIterator == ranksBelowStartingRank.end())
        {
            break;
        }
        possibleMoves.insert(ChessSquare(*destinationFileIterator, *destinationRankIterator));
        destinationRankIterator++;
    }
    
    // decreasing rank and increasing file path:
    destinationRankIterator = ranksBelowStartingRank.begin();
    for (auto destinationFileIterator = filesAboveStartingFile.begin(); destinationFileIterator != filesAboveStartingFile.end(); ++destinationFileIterator)
    {
        if (destinationRankIterator == ranksBelowStartingRank.end())
        {
            break;
        }
        possibleMoves.insert(ChessSquare(*destinationFileIterator, *destinationRankIterator));
        destinationRankIterator++;
    }
    
    return possibleMoves;
}

ExtendedSet<ChessSquare> Chess::populateEmptyBoardCardinalsFromStartLocation(Chess::File startingFile, Chess::Rank startingRank)
{
    // Handle the file squares
    ExtendedSet<ChessSquare> moves;
    std::vector<Rank> destinationRanks = allRanksExcept(startingRank);
    for (auto endingRankIterator = destinationRanks.begin(); endingRankIterator !=destinationRanks.end(); ++endingRankIterator)
    {
        moves.insert(ChessSquare(startingFile, *endingRankIterator));
    }
    // add rank squares
    std::vector<File> destinationFiles = allFilesExcept(startingFile);
    for (auto endingFileIterator = destinationFiles.begin(); endingFileIterator != destinationFiles.end(); ++endingFileIterator)
    {
        moves.insert(ChessSquare(*endingFileIterator, startingRank));
    }
    
    return moves;
}

ExtendedSet<ChessSquare> Chess::populateAllAdjacentSquaresFromStartLocation(Chess::File startingFile, Chess::Rank startingRank)
{
    ExtendedSet<ChessSquare> moves;
    vector<File> adjacentFiles = allFilesWithinOneStepFrom(startingFile);
    vector<Rank> adjacentRanks = allRanksWithinOneStepFrom(startingRank);
    for (auto fileIt = adjacentFiles.begin(); fileIt != adjacentFiles.end(); fileIt++)
    {
        for (auto rankIt = adjacentRanks.begin(); rankIt != adjacentRanks.end(); rankIt++)
        {
            if ((startingFile != *fileIt) || (startingRank != *rankIt))
            {
                moves.insert(ChessSquare(*fileIt, *rankIt));
            }
        }
    }
    return moves;
}
