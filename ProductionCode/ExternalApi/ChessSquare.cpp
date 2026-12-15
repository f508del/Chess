//
//  ChessSquare.cpp
//  Chess
//
//  Created by Trevor Phillips on 2021-04-02.
//
//

#include "ChessSquare.hpp"
#include <cctype>
#include <tuple>

using namespace Chess;

ChessSquare::ChessSquare(File file, Rank rank)
: file_(file)
, rank_(rank)
{
    switch(rank)
    {
        case Rank::R1:
            deprecatedRank_ = 1;
            break;
        case Rank::R2:
            deprecatedRank_ = 2;
            break;
        case Rank::R3:
            deprecatedRank_ = 3;
            break;
        case Rank::R4:
            deprecatedRank_ = 4;
            break;
        case Rank::R5:
            deprecatedRank_ = 5;
            break;
        case Rank::R6:
            deprecatedRank_ = 6;
            break;
        case Rank::R7:
            deprecatedRank_ = 7;
            break;
        case Rank::R8:
            deprecatedRank_ = 8;
            break;
    }
    
}

File ChessSquare::file() const noexcept
{
    return file_;
}

Rank ChessSquare::rank() const noexcept
{
    return rank_;
}

unsigned int ChessSquare::dep_Rank() const noexcept
{
   return deprecatedRank_;
}

bool ChessSquare::operator<(const ChessSquare& otherSquare) const noexcept
{
    return std::tie(file_, rank_) < std::tie(otherSquare.file_, otherSquare.rank_);
}

bool ChessSquare::operator==(const ChessSquare& otherSquare) const noexcept
{
    return ((file_ == otherSquare.file_) && (rank_ == otherSquare.rank_));
}

bool ChessSquare::operator!=(const ChessSquare& otherSquare) const noexcept
{
    return ((file_ != otherSquare.file_) || (rank_ != otherSquare.rank_));
}
