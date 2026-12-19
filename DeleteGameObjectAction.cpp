#include "DeleteGameObjectAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "GameObject.h"

DeleteGameObjectAction::DeleteGameObjectAction(ApplicationManager* pApp)
	: Action(pApp), isCancelled(false)
{
}

DeleteGameObjectAction::~DeleteGameObjectAction()
{
}

void DeleteGameObjectAction::CancelAction()
{
	isCancelled = true;
	pManager->GetOutput()->PrintMessage("Delete Game Object action cancelled.");
}

void DeleteGameObjectAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	isCancelled = false;
	pOut->PrintMessage("Delete Game Object: Click on the cell containing the object to delete (or Cancel icon)...");

	while (true)
	{
		int x = -1, y = -1;
		pIn->GetPointClicked(x, y);

		if (pIn->IsCancel(x, y))
		{
			CancelAction();
			return;
		}

		CellPosition pos = pIn->GetCellFromPixels(x, y);
		if (!pos.IsValidCell())
		{
			pOut->PrintMessage("Error: Click is outside the grid! Click a valid cell or click Cancel icon to cancel...");
			continue;
		}

		if (pGrid->GetGameObject(pos) == NULL)
		{
			pOut->PrintMessage("Error: Cell is empty! Click a cell with a Card/Elevator or click Cancel icon to cancel...");
			continue;
		}

		targetPos = pos;
		pOut->ClearStatusBar();
		return;
	}
}

void DeleteGameObjectAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	GameObject* pObj = pGrid->GetGameObject(targetPos);
	if (!pObj)
		return;

	// If removing an Elevator, detach its cell from all other Elevators' target arrays
	if (pGrid->HasElevator(targetPos) != NULL)
	{
		pGrid->DetachElevatorFromGroups(targetPos);
	}

	pGrid->RemoveObjectFromCell(targetPos);
	delete pObj;

	pOut->PrintMessage("Game object in cell " + to_string(targetPos.GetCellNum()) + " deleted successfully.");
}
