//
//  ChessPathCalculators.hpp
//  Chess
//
//  Created by Trevor Phillips on 2026-12-02.
//

#pragma once

#include "ChessFile.hpp"
#include "ChessRank.hpp"
#include "ExtendedSet.hpp"

class ChessSquare;

namespace Chess
{
    ExtendedSet<ChessSquare> populateEmptyBoardDiagonalsFromStartLocation(Chess::File startingFile, Chess::Rank startingRank);
    ExtendedSet<ChessSquare> populateEmptyBoardCardinalsFromStartLocation(Chess::File startingFile, Chess::Rank startingRank);
    ExtendedSet<ChessSquare> populateAllAdjacentSquaresFromStartLocation(Chess::File startingFile, Chess::Rank startingRank);
}
