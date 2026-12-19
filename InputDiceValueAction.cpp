#include "InputDiceValueAction.h"

#include "Grid.h"
#include "Player.h"
#include "RollDiceAction.h"

InputDiceValueAction::InputDiceValueAction(ApplicationManager* pApp)
	: Action(pApp), diceValue(0), canExecute(false), fallbackToRollDice(false)
{
}

InputDiceValueAction::~InputDiceValueAction()
{
}

void InputDiceValueAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	canExecute = false;
	fallbackToRollDice = false;
	diceValue = 0;

	if (pGrid->GetEndGame())
		return;

	Player* pPlayer = pGrid->GetCurrentPlayer();
	if (!pPlayer)
		return;

	// If player is banned, do not charge coins or prompt for a dice value
	if (pPlayer->GetBannedTurns() > 0)
	{
		canExecute = true;
		return;
	}

	// Minimum cost for any valid choice (1..6) is 5 * 1 = 5 coins
	if (pPlayer->GetWallet() < 5)
	{
		pGrid->PrintErrorMessage("You do not have enough coins to perform the action. Click to continue...");
		fallbackToRollDice = true;
		return;
	}

	pOut->PrintMessage("Please enter a dice value between 1-6:");
	int val = 0;
	while (!pIn->TryGetInteger(pOut, val) || val < 1 || val > 6)
	{
		pOut->PrintMessage("Invalid number! Please enter a dice value between 1-6:");
	}
	pOut->ClearStatusBar();

	// Verify player has at least 5*t coins for the chosen value t
	if (pPlayer->GetWallet() < 5 * val)
	{
		pGrid->PrintErrorMessage("You do not have enough coins to perform the action. Click to continue...");
		fallbackToRollDice = true;
		return;
	}

	diceValue = val;
	canExecute = true;
}

void InputDiceValueAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	if (pGrid->GetEndGame())
	{
		pGrid->PrintWinnerMessage(true);
		return;
	}

	ReadActionParameters();

	if (fallbackToRollDice)
	{
		RollDiceAction rollAction(pManager);
		rollAction.Execute();
		if (!pGrid->GetEndGame())
		{
			pOut->PrintMessage("Error: Not enough coins for Input Dice Value. Normal Roll Dice was executed automatically.");
		}
		return;
	}

	if (!canExecute)
		return;

	Player* pPlayer = pGrid->GetCurrentPlayer();
	if (!pPlayer)
		return;

	if (pPlayer->GetBannedTurns() > 0)
	{
		pPlayer->Move(pGrid, 0);
	}
	else
	{
		int fee = 5 * diceValue;
		pPlayer->SetWallet(pPlayer->GetWallet() - fee);
		pPlayer->Move(pGrid, diceValue, true);
	}

	bool inFinalRound = pGrid->IsFinalRound() && !pGrid->GetEndGame();
	pGrid->AdvanceCurrentPlayer();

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
