//
//  Knight.cpp
//  Chess
//
//  Created by Trevor Phillips on 2021-04-04.
//
//

#include "Knight.hpp"

using namespace Chess;

Knight::Knight(PieceAffiliation affiliation)
: affiliation_(affiliation)
{
    ExtendedSet<ChessSquare> moves;
    moves.insert(ChessSquare(File::B, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::B, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::B, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R2));
    moves.insert(ChessSquare(File::B, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::B, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::B, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::B, Rank::R7));
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::B, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::B, Rank::R8));
    moves.insert(ChessSquare(File::C, Rank::R7));
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::B, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R8));
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::B, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R7));
    moves.insert(ChessSquare(File::B, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::A, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R2));
    moves.insert(ChessSquare(File::A, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R1));
    moves.insert(ChessSquare(File::A, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R2));
    moves.insert(ChessSquare(File::C, Rank::R1));
    moves.insert(ChessSquare(File::A, Rank::R1));
    moves.insert(ChessSquare(File::A, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R2));
    moves.insert(ChessSquare(File::A, Rank::R2));
    moves.insert(ChessSquare(File::A, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R7));
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::A, Rank::R3));
    moves.insert(ChessSquare(File::A, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::C, Rank::R8));
    moves.insert(ChessSquare(File::D, Rank::R7));
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::A, Rank::R4));
    moves.insert(ChessSquare(File::A, Rank::R8));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R8));
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::A, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R7));
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::A, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::B, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R2));
    moves.insert(ChessSquare(File::B, Rank::R3));
    moves.insert(ChessSquare(File::A, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R1));
    moves.insert(ChessSquare(File::B, Rank::R4));
    moves.insert(ChessSquare(File::A, Rank::R3));
    moves.insert(ChessSquare(File::A, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R2));
    moves.insert(ChessSquare(File::D, Rank::R1));
    moves.insert(ChessSquare(File::B, Rank::R1));
    moves.insert(ChessSquare(File::B, Rank::R5));
    moves.insert(ChessSquare(File::A, Rank::R4));
    moves.insert(ChessSquare(File::A, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R2));
    moves.insert(ChessSquare(File::B, Rank::R2));
    moves.insert(ChessSquare(File::B, Rank::R6));
    moves.insert(ChessSquare(File::A, Rank::R5));
    moves.insert(ChessSquare(File::A, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R7));
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::B, Rank::R3));
    moves.insert(ChessSquare(File::B, Rank::R7));
    moves.insert(ChessSquare(File::A, Rank::R6));
    moves.insert(ChessSquare(File::A, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::D, Rank::R8));
    moves.insert(ChessSquare(File::E, Rank::R7));
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::B, Rank::R4));
    moves.insert(ChessSquare(File::B, Rank::R8));
    moves.insert(ChessSquare(File::A, Rank::R7));
    moves.insert(ChessSquare(File::A, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R8));
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::B, Rank::R5));
    moves.insert(ChessSquare(File::A, Rank::R8));
    moves.insert(ChessSquare(File::A, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R7));
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::B, Rank::R6));
    moves.insert(ChessSquare(File::A, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::C, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R2));
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::B, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R1));
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::B, Rank::R3));
    moves.insert(ChessSquare(File::B, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R2));
    moves.insert(ChessSquare(File::E, Rank::R1));
    moves.insert(ChessSquare(File::C, Rank::R1));
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::B, Rank::R4));
    moves.insert(ChessSquare(File::B, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R2));
    moves.insert(ChessSquare(File::C, Rank::R2));
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::B, Rank::R5));
    moves.insert(ChessSquare(File::B, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R7));
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R7));
    moves.insert(ChessSquare(File::B, Rank::R6));
    moves.insert(ChessSquare(File::B, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::E, Rank::R8));
    moves.insert(ChessSquare(File::F, Rank::R7));
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R8));
    moves.insert(ChessSquare(File::B, Rank::R7));
    moves.insert(ChessSquare(File::B, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R8));
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::B, Rank::R8));
    moves.insert(ChessSquare(File::B, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R7));
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::B, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::D, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::G, Rank::R2));
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::G, Rank::R3));
    moves.insert(ChessSquare(File::G, Rank::R1));
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R3));
    moves.insert(ChessSquare(File::C, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::G, Rank::R4));
    moves.insert(ChessSquare(File::G, Rank::R2));
    moves.insert(ChessSquare(File::F, Rank::R1));
    moves.insert(ChessSquare(File::D, Rank::R1));
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R4));
    moves.insert(ChessSquare(File::C, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::G, Rank::R5));
    moves.insert(ChessSquare(File::G, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R2));
    moves.insert(ChessSquare(File::D, Rank::R2));
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R7));
    moves.insert(ChessSquare(File::G, Rank::R6));
    moves.insert(ChessSquare(File::G, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R7));
    moves.insert(ChessSquare(File::C, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::F, Rank::R8));
    moves.insert(ChessSquare(File::G, Rank::R7));
    moves.insert(ChessSquare(File::G, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R8));
    moves.insert(ChessSquare(File::C, Rank::R7));
    moves.insert(ChessSquare(File::C, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R8));
    moves.insert(ChessSquare(File::G, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::C, Rank::R8));
    moves.insert(ChessSquare(File::C, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R7));
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::C, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::E, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R3));
    moves.insert(ChessSquare(File::H, Rank::R2));
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R4));
    moves.insert(ChessSquare(File::H, Rank::R3));
    moves.insert(ChessSquare(File::H, Rank::R1));
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R3));
    moves.insert(ChessSquare(File::D, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R5));
    moves.insert(ChessSquare(File::H, Rank::R4));
    moves.insert(ChessSquare(File::H, Rank::R2));
    moves.insert(ChessSquare(File::G, Rank::R1));
    moves.insert(ChessSquare(File::E, Rank::R1));
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R4));
    moves.insert(ChessSquare(File::D, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R6));
    moves.insert(ChessSquare(File::H, Rank::R5));
    moves.insert(ChessSquare(File::H, Rank::R3));
    moves.insert(ChessSquare(File::G, Rank::R2));
    moves.insert(ChessSquare(File::E, Rank::R2));
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R7));
    moves.insert(ChessSquare(File::H, Rank::R6));
    moves.insert(ChessSquare(File::H, Rank::R4));
    moves.insert(ChessSquare(File::G, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R7));
    moves.insert(ChessSquare(File::D, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R8));
    moves.insert(ChessSquare(File::H, Rank::R7));
    moves.insert(ChessSquare(File::H, Rank::R5));
    moves.insert(ChessSquare(File::G, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R8));
    moves.insert(ChessSquare(File::D, Rank::R7));
    moves.insert(ChessSquare(File::D, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R8));
    moves.insert(ChessSquare(File::H, Rank::R6));
    moves.insert(ChessSquare(File::G, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::D, Rank::R8));
    moves.insert(ChessSquare(File::D, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R7));
    moves.insert(ChessSquare(File::G, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::D, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::F, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R3));
    moves.insert(ChessSquare(File::E, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R5));
    moves.insert(ChessSquare(File::H, Rank::R1));
    moves.insert(ChessSquare(File::F, Rank::R1));
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R4));
    moves.insert(ChessSquare(File::E, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R6));
    moves.insert(ChessSquare(File::H, Rank::R2));
    moves.insert(ChessSquare(File::F, Rank::R2));
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R7));
    moves.insert(ChessSquare(File::H, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R7));
    moves.insert(ChessSquare(File::E, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R8));
    moves.insert(ChessSquare(File::H, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R8));
    moves.insert(ChessSquare(File::E, Rank::R7));
    moves.insert(ChessSquare(File::E, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::E, Rank::R8));
    moves.insert(ChessSquare(File::E, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::H, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::E, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::G, Rank::R8)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R1)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R3));
    moves.insert(ChessSquare(File::F, Rank::R1));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R2)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R1));
    moves.insert(ChessSquare(File::G, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R4));
    moves.insert(ChessSquare(File::F, Rank::R2));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R3)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R2));
    moves.insert(ChessSquare(File::G, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R3));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R4)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R3));
    moves.insert(ChessSquare(File::G, Rank::R7));
    moves.insert(ChessSquare(File::F, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R4));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R5)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R4));
    moves.insert(ChessSquare(File::G, Rank::R8));
    moves.insert(ChessSquare(File::F, Rank::R7));
    moves.insert(ChessSquare(File::F, Rank::R5));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R6)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R5));
    moves.insert(ChessSquare(File::F, Rank::R8));
    moves.insert(ChessSquare(File::F, Rank::R6));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R7)] = moves;
    
    moves.clear();
    moves.insert(ChessSquare(File::G, Rank::R6));
    moves.insert(ChessSquare(File::F, Rank::R7));
    emptyBoardMoves_[ChessSquare(File::H, Rank::R8)] = moves;
}

Knight::~Knight()
{
}

ExtendedSet<ChessSquare> Knight::potentialEmptyBoardMovesFrom(const ChessSquare& startingSquare) const
{
    if (emptyBoardMoves_.find(startingSquare) != emptyBoardMoves_.end())
    {
        return emptyBoardMoves_.at(startingSquare);
    }
    
    return ExtendedSet<ChessSquare>();
}

ExtendedSet<ChessSquare> Knight::potentialCaptureMovesFrom(const ChessSquare& startingSquare) const
{
    return potentialEmptyBoardMovesFrom(startingSquare);
}

ExtendedSet<ChessSquare> Knight::potentialEmptyOrCaptureMovesFrom(const ChessSquare &startingSquare) const
{
    return potentialEmptyBoardMovesFrom(startingSquare);
}

PieceAffiliation Knight::affiliation() const
{
   return affiliation_;
}

PieceType Knight::pieceType() const
{
    return PieceType::KNIGHT;
}

bool Knight::pieceCanJumpOtherPieces() const
{
    return true;
}
