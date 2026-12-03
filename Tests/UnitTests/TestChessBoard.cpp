//
//  TestChessBoard.cpp
//  Chess
//
//  Created by Trevor Phillips on 2025-01-04.
//

#include "Catch.hpp"
#include "ChessBoard.hpp"
#include "InternalChessMove.hpp"

using namespace Chess;

TEST_CASE("Testing the ChessBoard object")
{
    SECTION("On a fresh board, can query whether a clear path exists, running vertically positive, open path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::C,Rank::R2), ChessSquare(File::C,Rank::R4)) == true);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running vertically positive, blocked path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::A,Rank::R1), ChessSquare(File::A,Rank::R3)) == false);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running vertically negative, open path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::A,Rank::R7), ChessSquare(File::A,Rank::R5)) == true);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running vertically negative, blocked path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::A,Rank::R8), ChessSquare(File::A,Rank::R6)) == false);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running horizontally positive, open path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::A,Rank::R3), ChessSquare(File::E,Rank::R3)) == true);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running horizontally positive, blocked path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::A,Rank::R1), ChessSquare(File::E,Rank::R1)) == false);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running horizontally negative, open path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::E,Rank::R3), ChessSquare(File::A,Rank::R3)) == true);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running horizontally negative, blocked path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::E,Rank::R1), ChessSquare(File::A,Rank::R1)) == false);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running diagonally, open path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::C,Rank::R2), ChessSquare(File::F,Rank::R5)) == true);
    }
    
    SECTION("On a fresh board, can query whether a clear path exists, running diagonally, blocked path")
    {
        ChessBoard board;
        board.resetBoard();
        CHECK(board.squaresBetweenEndPointsAreEmpty(ChessSquare(File::C,Rank::R1), ChessSquare(File::F,Rank::R4)) == false);
    }
    
    SECTION("When the board is reset, the pieces in the 1st and 2nd ranks are all white")
    {
        ChessBoard board;
        board.resetBoard();
        
        auto filesToIterate = allFiles();
        for (auto fileIterator = filesToIterate.begin(); fileIterator != filesToIterate.end(); fileIterator++)
        {
            CHECK(board.whitePieceExistsAt(ChessSquare(*fileIterator, Rank::R1)));
            CHECK(board.whitePieceExistsAt(ChessSquare(*fileIterator, Rank::R2)));
        }
    }
    
    SECTION("When the board is reset, the pieces in the 7th and 8th ranks are all black")
    {
        ChessBoard board;
        board.resetBoard();
        
        auto filesToIterate = allFiles();
        for (auto fileIterator = filesToIterate.begin(); fileIterator != filesToIterate.end(); fileIterator++)
        {
            CHECK(board.blackPieceExistsAt(ChessSquare(*fileIterator, Rank::R7)));
            CHECK(board.blackPieceExistsAt(ChessSquare(*fileIterator, Rank::R8)));
        }
    }
    
    SECTION("When the board is reset, the white king is at e 1")
    {
        ChessBoard board;
        board.resetBoard();
        
        CHECK(Rank::R1 == (board.currentKingSquare(Chess::PieceAffiliation::WHITE_PIECE))->rank());
        CHECK(File::E == (board.currentKingSquare(Chess::PieceAffiliation::WHITE_PIECE))->file());
    }
    
    SECTION("When the board is reset, the black king is at e 8")
    {
        ChessBoard board;
        board.resetBoard();
        
        CHECK(Rank::R8 == (board.currentKingSquare(Chess::PieceAffiliation::BLACK_PIECE))->rank());
        CHECK(File::E == (board.currentKingSquare(Chess::PieceAffiliation::BLACK_PIECE))->file());
    }
    
    SECTION("Current king square will be updated as game progresses")
    {
        ChessBoard board;
        board.resetBoard();
        
        InternalChessMove pawnMove;
        pawnMove.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE, ChessSquare(File::E,Rank::R2),
                                                 PieceAffiliation::WHITE_PIECE, PieceType::PAWN));
        pawnMove.addValidMoveElement(MoveElement(MoveElementAction::PLACE_PIECE, ChessSquare(File::E,Rank::R4),
                                                 PieceAffiliation::WHITE_PIECE, PieceType::PAWN));
        
        InternalChessMove kingMove;
        kingMove.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE, ChessSquare(File::E,Rank::R1),
                                                 PieceAffiliation::WHITE_PIECE, PieceType::KING));
        kingMove.addValidMoveElement(MoveElement(MoveElementAction::PLACE_PIECE, ChessSquare(File::E,Rank::R2),
                                                 PieceAffiliation::WHITE_PIECE, PieceType::KING));
        
        board.applyMove(pawnMove);
        board.applyMove(kingMove);
        
        CHECK(Rank::R2 == (board.currentKingSquare(Chess::PieceAffiliation::WHITE_PIECE))->rank());
        CHECK(File::E == (board.currentKingSquare(Chess::PieceAffiliation::WHITE_PIECE))->file());
    }
    
    SECTION("Squares can be queried as to whether any move has touched them yet")
    {
        ChessBoard board;
        board.resetBoard();
        
        CHECK(!board.hasAnyMoveTouchedSquare(ChessSquare(File::A, Rank::R2)));
        
        InternalChessMove pawnMove;
        pawnMove.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE, ChessSquare(File::A,Rank::R2),
                                                 PieceAffiliation::WHITE_PIECE, PieceType::PAWN));
        pawnMove.addValidMoveElement(MoveElement(MoveElementAction::PLACE_PIECE, ChessSquare(File::A,Rank::R4),
                                                 PieceAffiliation::WHITE_PIECE, PieceType::PAWN));
        
        board.applyMove(pawnMove);
        
        CHECK(board.hasAnyMoveTouchedSquare(ChessSquare(File::A, Rank::R2)));
        
        board.resetBoard();
        CHECK(!board.hasAnyMoveTouchedSquare(ChessSquare(File::A, Rank::R2)));
    }
}

