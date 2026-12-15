//
//  ChessMoveValidator.cpp
//  Chess
//
//  Created by Trevor Phillips on 2020-12-30.
//
//

#include "ChessMoveValidator.hpp"

#include "ChessBoard.hpp"
#include "ChessGameHistory.hpp"
#include "ChessMoveRequest.hpp"
#include "ChessPathCalculators.hpp"
#include "ChessSquare.hpp"
#include "I_ChessPiece.hpp"
#include "InternalChessMove.hpp"

using namespace std;
using namespace Chess;

ChessMoveValidator::ChessMoveValidator(const ChessBoard& board, const ChessGameHistory& gameHistory)
: board_(board)
, gameHistory_(gameHistory)
{

}

ChessMoveValidator::~ChessMoveValidator()
{

}

InternalChessMove ChessMoveValidator::validateMove(const ChessMoveRequest& currentMove)
{
    if (!currentMove.isOnTheBoard())
    {
        return MoveValidity::END_SQUARE_NOT_ON_BOARD;
    }

    const I_ChessPiece* currentPiece = board_.pieceAt(currentMove.startingSquare());
    if (nullptr == currentPiece)
    {
        return MoveValidity::NO_PIECE_AT_STARTING_LOCATION;
    }
    
    if ((currentPiece->affiliation() != board_.playerToMakeNextMove()))
    {
        return MoveValidity::OPPOSING_PLAYERS_PIECE;
    }
    
    if (!board_.squaresBetweenEndPointsAreEmpty(currentMove.startingSquare(), currentMove.endingSquare()) && !currentPiece->pieceCanJumpOtherPieces())
    {
        return MoveValidity::PATH_BLOCKED_BY_OTHER_PIECES;
    }
    
    if (enPassantIsCurrentlyPossible() && enPassantIsBeingAttempted(currentMove))
    {
        InternalChessMove internalMove = assembleValidMove(currentMove);
        ChessSquare bypassedSquare(currentMove.endingSquare().file(),
                                   currentMove.startingSquare().rank());
        internalMove.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE,
                                             bypassedSquare,
                                             oppositePieceAffiliation(board_.playerToMakeNextMove()),
                                             Chess::PieceType::PAWN));
        
        if (movingPlayersKingWouldBeInCheckAfterApplyingProposedMove(internalMove))
        {
            return MoveValidity::CANNOT_LEAVE_KING_IN_DANGER;
        }
        
        return internalMove;
    }
    
    if (!board_.anyPieceExistsAt(currentMove.endingSquare()))
    {
        ExtendedSet<ChessSquare> potentialEmptyBoardMoves = currentPiece->potentialEmptyBoardMovesFrom(currentMove.startingSquare());
        if ((currentPiece->pieceType() == PieceType::KING) && (!board_.hasAnyMoveTouchedSquare(currentMove.startingSquare())))
        {
            File rookStartingFile = currentMove.endingSquare().file() == File::G ? File::H : File::A;
            if (!board_.hasAnyMoveTouchedSquare(ChessSquare(rookStartingFile, currentMove.startingSquare().rank()))
                && castlingPathIsNotThreatenedByColor(currentMove.startingSquare(), currentMove.endingSquare(), oppositePieceAffiliation(board_.playerToMakeNextMove())))
            {
                // Castling may be possible...
                potentialEmptyBoardMoves.insert(ChessSquare(File::G, currentMove.startingSquare().rank()));
                potentialEmptyBoardMoves.insert(ChessSquare(File::C, currentMove.startingSquare().rank()));
            }
        }
        
        if (!potentialEmptyBoardMoves.contains(currentMove.endingSquare()))
        {
            return MoveValidity::NOT_LEGAL_DESTINATION_FOR_CURRENT_PIECE;
        }
    }
    else
    {
        // a piece exists at destination square...
        ExtendedSet<ChessSquare> potentialCaptureMoves = currentPiece->potentialCaptureMovesFrom(currentMove.startingSquare());
        if (!potentialCaptureMoves.contains(currentMove.endingSquare()))
        {
            return MoveValidity::NOT_LEGAL_DESTINATION_FOR_CURRENT_PIECE;
        }
        
        if ((currentPiece->affiliation() ==
             (board_.pieceAt(currentMove.endingSquare())->affiliation())))
        {
            return MoveValidity::DESTINATION_BLOCKED_BY_EXISTING_PIECE;
        }
    }
    
    InternalChessMove potentiallyValidMove = assembleValidMove(currentMove);
    
    if ((currentPiece->pieceType() == PieceType::KING) &&
        (currentMove.startingSquare().file() == File::E) &&
        (currentMove.endingSquare().file() == File::G || currentMove.endingSquare().file() == File::C))
    {
        File rookStartingFile = currentMove.endingSquare().file() == File::G ? File::H : File::A;
        File rookEndingFile = rookStartingFile == File::H ? File::F : File::D;
        // castling is requested, add the rook shift into the move.
        potentiallyValidMove.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE,
                                             ChessSquare(rookStartingFile, currentMove.startingSquare().rank()),
                                             board_.playerToMakeNextMove(),
                                             Chess::PieceType::ROOK));
        potentiallyValidMove.addValidMoveElement(MoveElement(MoveElementAction::PLACE_PIECE,
                                             ChessSquare(rookEndingFile, currentMove.startingSquare().rank()),
                                             board_.playerToMakeNextMove(),
                                             Chess::PieceType::ROOK));
    }
    
    
    
    if (movingPlayersKingWouldBeInCheckAfterApplyingProposedMove(potentiallyValidMove))
    {
        return MoveValidity::CANNOT_LEAVE_KING_IN_DANGER;
    }

    return potentiallyValidMove;
}

bool ChessMoveValidator::isSquareThreatenedByColor(const ChessSquare& square, PieceAffiliation attackingColor)
{
    if (findSquareOfPieceThatCouldCapture(square, attackingColor, board_))
    {
        return true;
    }
    return false;
}

expected<ChessSquare, SquareLookupError> ChessMoveValidator::findSquareOfPieceThatCouldCapture(
    const ChessSquare& squareInThreat, Chess::PieceAffiliation attackingColor, const ChessBoard& currentBoard)
{
    list<ChessSquare> attackingPieces = currentBoard.allSquaresOccupiedByColor(attackingColor);
    for (auto attackingPieceLocationIterator = attackingPieces.begin(); attackingPieceLocationIterator != attackingPieces.end();
         attackingPieceLocationIterator++)
    {
        const I_ChessPiece* currentPiece = currentBoard.pieceAt(*attackingPieceLocationIterator);
        ExtendedSet<ChessSquare> potentialCaptureMoves = currentPiece->potentialCaptureMovesFrom(*attackingPieceLocationIterator);
        if (!potentialCaptureMoves.contains(squareInThreat))
        {
            continue;
        }
        
        ChessMoveRequest currentExaminedMove(*attackingPieceLocationIterator,squareInThreat);
        if (!currentBoard.squaresBetweenEndPointsAreEmpty(currentExaminedMove.startingSquare(), currentExaminedMove.endingSquare()) &&
            !currentPiece->pieceCanJumpOtherPieces())
        {
            continue;
        }
        
        return currentExaminedMove.startingSquare();
    }
    return unexpected(SquareLookupError::SQUARE_NOT_FOUND);
}

expected<ChessSquare, SquareLookupError> ChessMoveValidator::findSquareOfPieceThatCouldMoveTo(const ChessSquare& destinationSquare, Chess::PieceAffiliation movingColor)
{
    list<ChessSquare> movablePieces = board_.allSquaresOccupiedByColor(movingColor);
    for (auto movingPieceLocationIterator = movablePieces.begin(); movingPieceLocationIterator != movablePieces.end();
         movingPieceLocationIterator++)
    {
        const I_ChessPiece* currentPiece = board_.pieceAt(*movingPieceLocationIterator);
        ExtendedSet<ChessSquare> potentialMoves = currentPiece->potentialEmptyBoardMovesFrom(*movingPieceLocationIterator);
        if (!potentialMoves.contains(destinationSquare))
        {
            continue;
        }
        
        ChessMoveRequest currentExaminedMove(*movingPieceLocationIterator, destinationSquare);
        if (!board_.squaresBetweenEndPointsAreEmpty(currentExaminedMove.startingSquare(), currentExaminedMove.endingSquare()) &&
            !currentPiece->pieceCanJumpOtherPieces())
        {
            continue;
        }
        
        return currentExaminedMove.startingSquare();
    }
    return unexpected(SquareLookupError::SQUARE_NOT_FOUND);
}

list<InternalChessMove> ChessMoveValidator::findAllPotentialMovesFor(Chess::PieceAffiliation playerColor)
{
    list<InternalChessMove> potentialMoves;
    
    list<ChessSquare> movablePieces = board_.allSquaresOccupiedByColor(playerColor);
    for (auto movingPieceLocationIterator = movablePieces.begin(); movingPieceLocationIterator != movablePieces.end();
         movingPieceLocationIterator++)
    {
        const I_ChessPiece* currentPiece = board_.pieceAt(*movingPieceLocationIterator);
        ExtendedSet<ChessSquare> currentPiecePotentialMoves = currentPiece->potentialEmptyOrCaptureMovesFrom(*movingPieceLocationIterator);
        
        for (auto destinationIterator = currentPiecePotentialMoves.begin(); destinationIterator != currentPiecePotentialMoves.end(); destinationIterator++)
        {
            ChessMoveRequest potentialRequest(*movingPieceLocationIterator, *destinationIterator);
            
            InternalChessMove potentialInternalMove = validateMove(potentialRequest);
            
            if (potentialInternalMove.isValid())
            {
                potentialMoves.push_back(potentialInternalMove);
            }
        }
    }
    
    return potentialMoves;
}

bool ChessMoveValidator::enPassantIsCurrentlyPossible() const
{
    expected<ChessSquare, Chess::SquareLookupError> potentialStartingSquare = gameHistory_.mostRecentMoveStartingSquare();
    if (!potentialStartingSquare.has_value())
    {
        // no moves yet in the game!
        return false;
    }
    expected<ChessSquare, Chess::SquareLookupError> potentialEndingSquare = gameHistory_.mostRecentMoveEndingSquare();
    if (!potentialEndingSquare.has_value())
    {
        // no moves yet in the game!
        return false;
    }

    if (gameHistory_.mostRecentMovedPiece() == PieceType::PAWN)
    {
        // Check if moving more than one step:
        if (!populateAllAdjacentSquaresFromStartLocation(potentialStartingSquare->file(), potentialStartingSquare->rank()).contains(*potentialEndingSquare))
        {
            return true;
        }
    }
    return false;
}

bool ChessMoveValidator::enPassantIsBeingAttempted(const ChessMoveRequest& move) const
{
    expected<ChessSquare, Chess::SquareLookupError> potentialStartingSquare = gameHistory_.mostRecentMoveStartingSquare();
    if (!potentialStartingSquare.has_value())
    {
        // no moves yet in the game!
        return false;
    }
    
    expected<ChessSquare, Chess::SquareLookupError> potentialEndingSquare = gameHistory_.mostRecentMoveEndingSquare();
    if (!potentialEndingSquare.has_value())
    {
        // no moves yet in the game!
        return false;
    }
    
    list<ChessSquare> intermediateSquares = board_.listOfSquaresBetweenEndPoints(*potentialStartingSquare, *potentialEndingSquare);
    if (intermediateSquares.size() != 1)
    {
        return false;
    }
    
    Rank validEnPassantRank = intermediateSquares.front().rank();
    ChessSquare onlyValidEndingSquareForEnPassantMove(potentialStartingSquare->file(), validEnPassantRank);
    
    if (move.endingSquare() == onlyValidEndingSquareForEnPassantMove)
    {
        if (move.startingSquare().file() != move.endingSquare().file())
        {
            if (board_.pieceAt(move.startingSquare())->pieceType() == PieceType::PAWN)
            {
                return true;
            }
        }
    }
    
    return false;
}

bool ChessMoveValidator::movingPlayersKingWouldBeInCheckAfterApplyingProposedMove(const InternalChessMove& move)
{
    ChessBoard virtualBoard(board_);
    virtualBoard.applyMove(move);
    
    expected<ChessSquare, Chess::SquareLookupError> potentialKingSquare = virtualBoard.currentKingSquare(virtualBoard.playerToMakeNextMove());
    if (!potentialKingSquare.has_value())
    {
        return false;
    }
    bool checkStillExists = findSquareOfPieceThatCouldCapture(*(potentialKingSquare),
                                                              oppositePieceAffiliation(virtualBoard.playerToMakeNextMove()),
                                                              virtualBoard).has_value();
    
    return checkStillExists;
}

InternalChessMove ChessMoveValidator::assembleValidMove(const ChessMoveRequest& currentMove)
{
    InternalChessMove moveElements;
    
    // Start by "picking up" the piece at the starting square
    moveElements.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE,
                                                 currentMove.startingSquare(),
                                                 board_.playerToMakeNextMove(),
                                                 board_.pieceAt(currentMove.startingSquare())->pieceType()));
    
    // If the destination square has a piece on it, insert that removal element (validation done earlier...)
    if (board_.anyPieceExistsAt(currentMove.endingSquare()))
    {
        moveElements.addValidMoveElement(MoveElement(MoveElementAction::REMOVE_PIECE,
                                                     currentMove.endingSquare(),
                                                     oppositePieceAffiliation(board_.playerToMakeNextMove()),
                                                     board_.pieceAt(currentMove.endingSquare())->pieceType()));
    }
    
    // Now place the moving piece at the destination square
    moveElements.addValidMoveElement(MoveElement(MoveElementAction::PLACE_PIECE,
                                                 currentMove.endingSquare(),
                                                 board_.playerToMakeNextMove(),
                                                 board_.pieceAt(currentMove.startingSquare())->pieceType()));
    return moveElements;
}

bool ChessMoveValidator::castlingPathIsNotThreatenedByColor(const ChessSquare& startingSquare,
                                                    const ChessSquare& endingSquare,
                                                    Chess::PieceAffiliation threateningColor)
{
    if (isSquareThreatenedByColor(startingSquare, threateningColor))
    {
        return false;
    }
    if (isSquareThreatenedByColor(endingSquare, threateningColor))
    {
        return false;
    }
    File skippedFile = endingSquare.file() == File::G ? File::F : File::D;
    if (isSquareThreatenedByColor(ChessSquare(skippedFile, startingSquare.rank()), threateningColor))
    {
        return false;
    }
    return true;
}
