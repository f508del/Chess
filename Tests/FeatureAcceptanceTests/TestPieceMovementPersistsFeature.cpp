//
//  TestPieceMovementPersistsFeature.cpp
//  Chess
//
//  Created by Trevor Phillips on 2024-12-29.
//

#include "Catch.hpp"
#include "ChessEngine.hpp"
#include "ChessEngineTestHarness.hpp"
#include "ChessSquare.hpp"
#include "CommandDefines.hpp"

using namespace std;
using namespace Chess;

TEST_CASE("Testing that a moved piece is now only seen at its new location")
{
    SECTION("White pawn locations will update")
    {
        ChessEngineTestHarness testHarness;
        testHarness.setInputSequenceWithinANewGame({"a2a3", "c7c6", "a3a4"});

        testHarness.chessEngine().runChessEngine();

        CHECK(testHarness.lastKindOfPieceMoved() == PieceType::PAWN);
        CHECK(testHarness.lastMoveDisplayedMatches(ChessSquare(File::A,Rank::R3), ChessSquare(File::A,Rank::R4)));
    }
    
    SECTION("Cannot make the same move twice in a row")
    {
        ChessEngineTestHarness testHarness;
        testHarness.setInputSequenceWithinANewGame({"a2a3", "c7c6", "a2a3"});

        testHarness.chessEngine().runChessEngine();
        
        CHECK(testHarness.lastMoveRejectionReason() == MoveValidity::NO_PIECE_AT_STARTING_LOCATION);
    }
    
    SECTION("Bishops movement will persist")
    {
        ChessEngineTestHarness testHarness;
        testHarness.setInputSequenceWithinANewGame({"b2b3", "g7g6", "c1a3", "g6g5", "a3c5"});

        testHarness.chessEngine().runChessEngine();
        
        CHECK(testHarness.lastKindOfPieceMoved() == PieceType::BISHOP);
        CHECK(testHarness.lastMoveDisplayedMatches(ChessSquare(File::A,Rank::R3), ChessSquare(File::C,Rank::R5)));
    }
}
