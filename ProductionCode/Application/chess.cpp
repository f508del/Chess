/*
 ******************************************************************************
 *  
 * \file    chess.cpp
 * \project Chess
 *
 * \author  Trevor Phillips 
 * \date    2008/12/16
 *
 * Copyright 2008 ET Solutions. This software is open source, and falls under
 * the GPL. Any modification, expansion or linking to this code remains under
 * the GPL.
 *
 ******************************************************************************
 */


#include "ChessEngine.hpp"
#include "StringBasedOutputSystem.hpp"
#include "StringBasedInputSystem.hpp"
#include "TerminalWrapper.hpp"
#include "RandomAi.hpp"
#include "OutputSystemMuxer.hpp"
#include "TerminalBasedHumanChessPlayer.hpp"

int main(int /*argc*/, char** /*argv*/)
{
    RandomAi aiPlayer(Chess::PieceAffiliation::BLACK_PIECE);
    TerminalBasedHumanChessPlayer humanPlayer;

    OutputSystemMuxer outputMuxer({&aiPlayer, &humanPlayer});
    
	ChessEngine engine(humanPlayer, aiPlayer, outputMuxer);

	engine.runChessEngine();
	
	return 0;
}



