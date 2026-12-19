#include "NewGameAction.h"

#include "Grid.h"
#include "Output.h"

NewGameAction::NewGameAction(ApplicationManager* pApp) : Action(pApp)
{
}

NewGameAction::~NewGameAction()
{
}

void NewGameAction::ReadActionParameters()
{
	// No parameters required for New Game
}

void NewGameAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pGrid->ResetPlayers();
	pOut->PrintMessage("New Game started! All players reset to Cell 1 with 100 coins. Player 0's turn.");
}
