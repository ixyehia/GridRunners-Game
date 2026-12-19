#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <cstdlib>

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// No parameters to read from user
}

void RollDiceAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	// 1- Check if the Game is ended
	if (pGrid->GetEndGame())
	{
		pGrid->PrintWinnerMessage(true);
		return;
	}

	// 2- Get the current player from pGrid
	Player* pPlayer = pGrid->GetCurrentPlayer();
	if (!pPlayer)
		return;

	// 3- Execute turn (banned / zero-wallet / normal roll & move)
	if (pPlayer->GetBannedTurns() > 0)
	{
		int diceNumber = (pPlayer->GetTurnCount() == 3) ? (1 + rand() % 6) : 0;
		pPlayer->Move(pGrid, diceNumber);
	}
	else if (pPlayer->GetWallet() <= 0 && pPlayer->GetTurnCount() < 3)
	{
		pPlayer->Move(pGrid, 0);
	}
	else
	{
		int diceNumber = 1 + rand() % 6;

		if (pPlayer->GetTurnCount() < 3)
		{
			pGrid->PrintErrorMessage("Player " + to_string(pPlayer->GetPlayerNum()) +
									 " rolled " + to_string(diceNumber) + ". Click to continue...");
		}

		pPlayer->Move(pGrid, diceNumber);
	}

	bool inFinalRound = pGrid->IsFinalRound() && !pGrid->GetEndGame();

	// 5- Advance the current player number of pGrid
	pGrid->AdvanceCurrentPlayer();

	// 6- Announce winner if the 4-player final round just completed
	if (pGrid->GetEndGame())
	{
		pGrid->UpdateInterface();
		pGrid->PrintWinnerMessage(false);
	}
	else if (inFinalRound)
	{
		pOut->PrintMessage("A player reached Cell 99! Remaining players must finish this round.");
	}
}

RollDiceAction::~RollDiceAction()
{
}
