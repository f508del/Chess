//
//  ChessBoard.cpp
//  Chess
//
//  Created by Trevor Phillips on 2021-01-06.
//
//

#include "Bishop.hpp"
#include "ChessBoard.hpp"
#include "ChessMoveElement.hpp"
#include "ChessSquare.hpp"
#include "InternalChessMove.hpp"
#include "Pawn.hpp"
#include "Queen.hpp"
#include "Rook.hpp"
#include "King.hpp"
#include "Knight.hpp"

using namespace Chess;
using namespace std;

Pawn ChessBoard::whitePawnCapabilities_(PieceAffiliation::WHITE_PIECE);
Pawn ChessBoard::blackPawnCapabilities_(PieceAffiliation::BLACK_PIECE);
Knight ChessBoard::whiteKnightCapabilities_(PieceAffiliation::WHITE_PIECE);
Knight ChessBoard::blackKnightCapabilities_(PieceAffiliation::BLACK_PIECE);
Bishop ChessBoard::whiteBishopCapabilities_(PieceAffiliation::WHITE_PIECE);
Bishop ChessBoard::blackBishopCapabilities_(PieceAffiliation::BLACK_PIECE);
Rook ChessBoard::whiteRookCapabilities_(PieceAffiliation::WHITE_PIECE);
Rook ChessBoard::blackRookCapabilities_(PieceAffiliation::BLACK_PIECE);
Queen ChessBoard::whiteQueenCapabilities_(PieceAffiliation::WHITE_PIECE);
Queen ChessBoard::blackQueenCapabilities_(PieceAffiliation::BLACK_PIECE);
King ChessBoard::whiteKingCapabilities_(PieceAffiliation::WHITE_PIECE);
King ChessBoard::blackKingCapabilities_(PieceAffiliation::BLACK_PIECE);

ChessBoard::ChessBoard()
: playerToMakeNextMove_(PieceAffiliation::WHITE_PIECE)
{
   resetBoard();
}

ChessBoard::ChessBoard(const ChessBoard& src)
: playerToMakeNextMove_(src.playerToMakeNextMove_)
{
    touchedSquares_ = src.touchedSquares_;
    boardState_ = src.boardState_;
}

ChessBoard::~ChessBoard()
{

}

bool ChessBoard::anyPieceExistsAt(const ChessSquare& square) const
{
   return (boardState_.find(square) != boardState_.end());
}

bool ChessBoard::whitePieceExistsAt(const ChessSquare& square) const
{
   if (anyPieceExistsAt(square))
   {
      return (pieceAt(square)->affiliation() == PieceAffiliation::WHITE_PIECE);
   }
   return false;
}

bool ChessBoard::blackPieceExistsAt(const ChessSquare& square) const
{
   if (anyPieceExistsAt(square))
   {
      return (pieceAt(square)->affiliation() == PieceAffiliation::BLACK_PIECE);
   }
   return false;}

const I_ChessPiece* ChessBoard::pieceAt(const ChessSquare& square) const
{
   if (anyPieceExistsAt(square))
   {
       return boardState_.at(square);
   }
   return nullptr;
}

void ChessBoard::resetBoard()
{
    clearBoard();
    vector<File> allPawnFiles = allFiles();
    for (auto fileIterator = allPawnFiles.begin(); fileIterator != allPawnFiles.end(); fileIterator++)
    {
       boardState_[ChessSquare(*fileIterator, Rank::R2)] = &whitePawnCapabilities_;
       boardState_[ChessSquare(*fileIterator, Rank::R7)] = &blackPawnCapabilities_;
    }

    // setup the knights
    boardState_[ChessSquare(File::B, Rank::R1)] = &whiteKnightCapabilities_;
    boardState_[ChessSquare(File::G, Rank::R1)] = &whiteKnightCapabilities_;
    boardState_[ChessSquare(File::B, Rank::R8)] = &blackKnightCapabilities_;
    boardState_[ChessSquare(File::G, Rank::R8)] = &blackKnightCapabilities_;
    
    // setup the bishops
    boardState_[ChessSquare(File::C, Rank::R1)] = &whiteBishopCapabilities_;
    boardState_[ChessSquare(File::F, Rank::R1)] = &whiteBishopCapabilities_;
    boardState_[ChessSquare(File::C, Rank::R8)] = &blackBishopCapabilities_;
    boardState_[ChessSquare(File::F, Rank::R8)] = &blackBishopCapabilities_;
    
    // setup the rooks
    boardState_[ChessSquare(File::A, Rank::R1)] = &whiteRookCapabilities_;
    boardState_[ChessSquare(File::H, Rank::R1)] = &whiteRookCapabilities_;
    boardState_[ChessSquare(File::A, Rank::R8)] = &blackRookCapabilities_;
    boardState_[ChessSquare(File::H, Rank::R8)] = &blackRookCapabilities_;
    
    // setup the queens
    boardState_[ChessSquare(File::D, Rank::R1)] = &whiteQueenCapabilities_;
    boardState_[ChessSquare(File::D, Rank::R8)] = &blackQueenCapabilities_;
    
    // setup the kings
    boardState_[ChessSquare(File::E, Rank::R1)] = &whiteKingCapabilities_;
    boardState_[ChessSquare(File::E, Rank::R8)] = &blackKingCapabilities_;
}

PieceAffiliation ChessBoard::playerToMakeNextMove() const
{
    return playerToMakeNextMove_;
}

expected<ChessSquare, Chess::SquareLookupError> ChessBoard::currentKingSquare(Chess::PieceAffiliation affiliation) const
{
    King* kingOfInterest = (affiliation == Chess::PieceAffiliation::WHITE_PIECE ? &whiteKingCapabilities_ : &blackKingCapabilities_);
    
    for(auto boardIterator = boardState_.begin(); boardIterator != boardState_.end(); boardIterator++)
    {
        if (boardIterator->second == kingOfInterest)
        {
            return boardIterator->first;
        }
    }
    return unexpected(SquareLookupError::SQUARE_NOT_FOUND);
}

list<ChessSquare> ChessBoard::allSquaresOccupiedByColor(Chess::PieceAffiliation affiliation) const
{
    list<ChessSquare> occupiedSquares;
    for(auto boardIterator = boardState_.begin(); boardIterator != boardState_.end(); boardIterator++)
    {
        if (boardIterator->second->affiliation() == affiliation)
        {
            occupiedSquares.push_back(boardIterator->first);
        }
    }
    return occupiedSquares;
}

bool ChessBoard::hasAnyMoveTouchedSquare(const ChessSquare& square) const
{
    return (touchedSquares_.find(square) != touchedSquares_.end());;
}

bool ChessBoard::hasAnyPawnReachedFinalRank() const
{
    for(auto boardIterator = boardState_.begin(); boardIterator != boardState_.end(); boardIterator++)
    {
        if (boardIterator->second->pieceType() == PieceType::PAWN)
        {
            if (boardIterator->first.rank() == Rank::R1 || boardIterator->first.rank() == Rank::R8)
            {
                return true;
            }
        }
    }
    return false;
}

void ChessBoard::togglePlayerInitiative()
{
    playerToMakeNextMove_ = oppositePieceAffiliation(playerToMakeNextMove_);
}

void ChessBoard::clearBoard()
{
    boardState_.clear();
    touchedSquares_.clear();
}

bool ChessBoard::applyMove(const InternalChessMove& internalMove)
{
    for (auto it = internalMove.moveElements().begin(); it != internalMove.moveElements().end(); it++)
    {
        if (!applyMoveElement(*it))
        {
            return false;
        }
    }
    return true;
}

void ChessBoard::removePieceAtSquare(const ChessSquare& square)
{
    boardState_.erase(boardState_.find(square));
    touchedSquares_[square] = true;
}

list<ChessSquare> ChessBoard::listOfSquaresBetweenEndPoints(const ChessSquare& startSquare, const ChessSquare& endSquare) const
{
    if (startSquare == endSquare)
    {
        return {};
    }
    
    vector<File> filesBetween = allFilesBetween(startSquare.file(), endSquare.file());
    vector<Rank> ranksBetween = allRanksBetween(startSquare.rank(), endSquare.rank());
    
    bool rankDifferenceOfOne = (startSquare.rank() != endSquare.rank()) && ranksBetween.empty();
    bool fileDifferenceOfOne = (startSquare.file() != endSquare.file()) && filesBetween.empty();
    
    bool moveLikeAKnight = (rankDifferenceOfOne && filesBetween.size() == 1) || (fileDifferenceOfOne && ranksBetween.size() == 1);
    bool strictlyOneStepMovement = (ranksBetween.empty() && filesBetween.empty());
    if (strictlyOneStepMovement || moveLikeAKnight)
    {
        return {};
    }
    
    // Handle the case where the path is along a cardinal direction:
    if (ranksBetween.empty())
    {
        ranksBetween = vector<Rank>(filesBetween.size(), startSquare.rank());
    }
    
    if (filesBetween.empty())
    {
        filesBetween = vector<File>(ranksBetween.size(), startSquare.file());
    }
    
    // formulate the path:
    auto fileIterator = filesBetween.begin();
    list<ChessSquare> pathBetweenEndPoints;
    
    for (auto rankIterator = ranksBetween.begin(); rankIterator != ranksBetween.end(); rankIterator++)
    {
        if (fileIterator == filesBetween.end())
        {
            break;
        }
        
        pathBetweenEndPoints.push_back(ChessSquare(*fileIterator, *rankIterator));
        
        fileIterator++;
    }
    
    return pathBetweenEndPoints;
    
    //---------OLD implementation---------------//
    /*
    std::list<ChessSquare> pathBetweenEndPoints;
    
    int rankDifference = endSquare.dep_Rank() - startSquare.dep_Rank();
    int fileDifference = endSquare.dep_File() - startSquare.dep_File();
    
    // Will yield an increment of -1, 0, or 1 only.
    int rankIncrement = (rankDifference == 0) ? 0 : (rankDifference / abs(rankDifference));
    int fileIncrement = (fileDifference == 0) ? 0 : (fileDifference / abs(fileDifference));
    
    // handle the case for knight moves: (basically fancy math to avoid infinite loop below when checking knight moves)
    if (rankDifference * fileDifference != 0) // ignore pieces that move cardinal directions to avoid divide by zero
    {
        if (abs(rankDifference / fileDifference) == 2) // only knight moves have this ratio
        {
            rankIncrement *= 2;
        }
        if (abs(fileDifference / rankDifference) == 2) // this is the other half of possible knight moves
        {
            fileIncrement *= 2;
        }
    }
    
    unsigned int currentRank = startSquare.dep_Rank() + rankIncrement;
    char currentFile = startSquare.dep_File() + fileIncrement;
    while ((currentRank != endSquare.dep_Rank()) || (currentFile != endSquare.dep_File()))
    {
        pathBetweenEndPoints.push_back(ChessSquare(currentFile, currentRank));
        currentRank += rankIncrement;
        currentFile += fileIncrement;
    }
    return pathBetweenEndPoints;
     */
}

bool ChessBoard::squaresBetweenEndPointsAreEmpty(const ChessSquare& startSquare, const ChessSquare& endSquare) const
{
    std::list<ChessSquare> pathSquares = listOfSquaresBetweenEndPoints(startSquare, endSquare);
    
    for (auto it = pathSquares.begin(); it != pathSquares.end(); it++)
    {
        if (anyPieceExistsAt(*it))
        {
            return false;
        }
    }
    
    return true;
}

bool ChessBoard::reverseMove(const InternalChessMove& internalMove)
{
    for (auto it = internalMove.moveElements().rbegin(); it != internalMove.moveElements().rend(); it++)
    {
        if (!reverseMoveElement(*it))
        {
            return false;
        }
    }
    return true;
}

I_ChessPiece* ChessBoard::chessPieceOfTypeAndAffiliation(Chess::PieceType type, Chess::PieceAffiliation affiliation) const
{
    I_ChessPiece* piece = nullptr;
    
    if (affiliation == Chess::PieceAffiliation::WHITE_PIECE)
    {
        switch(type)
        {
            case Chess::PieceType::PAWN:
                piece = &whitePawnCapabilities_;
                break;
            case Chess::PieceType::KNIGHT:
                piece = &whiteKnightCapabilities_;
                break;
            case Chess::PieceType::BISHOP:
                piece = &whiteBishopCapabilities_;
                break;
            case Chess::PieceType::ROOK:
                piece = &whiteRookCapabilities_;
                break;
            case Chess::PieceType::QUEEN:
                piece = &whiteQueenCapabilities_;
                break;
            case Chess::PieceType::KING:
                piece = &whiteKingCapabilities_;
                break;
            default:
                break;
        }
    }
    else // Affiliation is black
    {
        switch(type)
        {
            case Chess::PieceType::PAWN:
                piece = &blackPawnCapabilities_;
                break;
            case Chess::PieceType::KNIGHT:
                piece = &blackKnightCapabilities_;
                break;
            case Chess::PieceType::BISHOP:
                piece = &blackBishopCapabilities_;
                break;
            case Chess::PieceType::ROOK:
                piece = &blackRookCapabilities_;
                break;
            case Chess::PieceType::QUEEN:
                piece = &blackQueenCapabilities_;
                break;
            case Chess::PieceType::KING:
                piece = &blackKingCapabilities_;
                break;
            default:
                break;
        }
    }
    
    return piece;
}

bool ChessBoard::applyMoveElement(const MoveElement& moveElement)
{
    if (moveElement.action_ == MoveElementAction::PLACE_PIECE)
    {
        return applyPlacePieceMoveElement(moveElement);
    }
    else if (moveElement.action_ == MoveElementAction::REMOVE_PIECE)
    {
        return applyRemovePieceMoveElement(moveElement);
    }
    // In this case it is a NO_ACTION, and should be accepted as is
    return true;
}

bool ChessBoard::applyPlacePieceMoveElement(const MoveElement& moveElement)
{
    const I_ChessPiece* pieceToPlace = chessPieceOfTypeAndAffiliation(moveElement.type_, moveElement.affiliation_);
    boardState_[moveElement.square_] = pieceToPlace;
    touchedSquares_[moveElement.square_] = true;
    return true;
}

bool ChessBoard::applyRemovePieceMoveElement(const MoveElement& moveElement)
{
    removePieceAtSquare(moveElement.square_);
    return true;
}

bool ChessBoard::reverseMoveElement(const MoveElement& moveElement)
{
    if (moveElement.action_ == MoveElementAction::REMOVE_PIECE)
    {
        return applyPlacePieceMoveElement(moveElement);
    }
    else if (moveElement.action_ == MoveElementAction::PLACE_PIECE)
    {
        return applyRemovePieceMoveElement(moveElement);
    }
    // In this case it is a NO_ACTION, and should be accepted as is
    return true;
}
