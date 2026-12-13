//
//  ChessRank.cpp
//  Chess
//
//  Created by Trevor Phillips on 2026-11-21.
//

#include "ChessRank.hpp"
#include <algorithm>

using namespace Chess;
using namespace std;

vector<Rank> Chess::allRanks()
{
    vector<Rank> ranks{
        Rank::R1,
        Rank::R2,
        Rank::R3,
        Rank::R4,
        Rank::R5,
        Rank::R6,
        Rank::R7,
        Rank::R8};
    return ranks;
};

vector<Rank> Chess::allRanksExcept(const Rank rank)
{
    vector<Rank> ranks = allRanks();
    
    for (auto rankIterator = ranks.begin(); rankIterator != ranks.end(); ++rankIterator)
    {
        if (rank == *rankIterator)
        {
            ranks.erase(rankIterator);
            return ranks;
        }
    }
    
    return ranks;
};

vector<Rank> Chess::allRanksIncreasingGreaterThan(const Rank rank)
{
    vector<Rank> ranks = allRanks();
    vector<Rank> resultRanks;
    bool reachedStartPoint = false;
    
    for (auto rankIterator = ranks.begin(); rankIterator != ranks.end(); ++rankIterator)
    {
        if (reachedStartPoint)
        {
            resultRanks.push_back(*rankIterator);
        }
        if (rank == *rankIterator)
        {
            reachedStartPoint = true;
        }
    }
    
    return resultRanks;
}

vector<Rank> Chess::allRanksDecreasingLessThan(const Rank rank)
{
    vector<Rank> ranks = allRanks();
    vector<Rank> resultRanks;
    bool reachedStartPoint = false;
    
    for (auto rankIterator = ranks.rbegin(); rankIterator != ranks.rend(); ++rankIterator)
    {
        if (reachedStartPoint)
        {
            resultRanks.push_back(*rankIterator);
        }
        if (rank == *rankIterator)
        {
            reachedStartPoint = true;
        }
    }
    
    return resultRanks;
}

std::vector<Rank> Chess::allRanksWithinOneStepFrom(const Rank rank)
{
    switch (rank)
    {
        case Rank::R1:
            return {Rank::R1, Rank::R2};
        case Rank::R2:
            return {Rank::R1, Rank::R2, Rank::R3};
        case Rank::R3:
            return {Rank::R2, Rank::R3, Rank::R4};
        case Rank::R4:
            return {Rank::R3, Rank::R4, Rank::R5};
        case Rank::R5:
            return {Rank::R4, Rank::R5, Rank::R6};
        case Rank::R6:
            return {Rank::R5, Rank::R6, Rank::R7};
        case Rank::R7:
            return {Rank::R6, Rank::R7, Rank::R8};
        case Rank::R8:
            return {Rank::R7, Rank::R8};
    }
    return vector<Rank>();
}

vector<Rank> Chess::allRanksBetween(const Rank start, const Rank end)
{
    if (start == end)
        return {};
    
    bool started = false;
    vector<Rank> ranks = allRanks();
    vector<Rank> resultRanks;
    bool willNeedReversing = false;
    
    for (auto rankIterator = ranks.begin(); rankIterator != ranks.end(); rankIterator++)
    {
        if (!started && ((start == *rankIterator) || (end == *rankIterator)))
        {
            started = true;
            if (start != *rankIterator)
            {
                willNeedReversing = true;
            }
            continue;
        }
        if (started && ((start == *rankIterator) || (end == *rankIterator)))
        {
            break;
        }
        if (started)
        {
            resultRanks.push_back(*rankIterator);
        }
    }
    
    if (willNeedReversing)
    {
        reverse(resultRanks.begin(), resultRanks.end());
    }
    
    return resultRanks;
}
