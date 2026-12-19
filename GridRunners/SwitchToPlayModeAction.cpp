#include "SwitchToPlayModeAction.h"

#include "Grid.h"
#include "Output.h"

SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) : Action(pApp)
{
}

SwitchToPlayModeAction::~SwitchToPlayModeAction()
{
}

void SwitchToPlayModeAction::ReadActionParameters()
{
}

void SwitchToPlayModeAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pGrid->ClearClipboard();
	pOut->CreatePlayModeToolBar();
	pGrid->ResetPlayers();
	pOut->PrintMessage("Switched to Play Mode! Player 0's turn.");
}
