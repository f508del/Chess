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
}

File ChessSquare::file() const noexcept
{
    return file_;
}

Rank ChessSquare::rank() const noexcept
{
    return rank_;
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
