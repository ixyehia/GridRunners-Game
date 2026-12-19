#include "SwitchToDesignModeAction.h"

#include "Grid.h"
#include "Output.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) : Action(pApp)
{
}

SwitchToDesignModeAction::~SwitchToDesignModeAction()
{
}

void SwitchToDesignModeAction::ReadActionParameters()
{
}

void SwitchToDesignModeAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	pGrid->ResetPlayers();
	pOut->CreateDesignModeToolBar();
	pOut->PrintMessage("Switched to Design Mode.");
}
