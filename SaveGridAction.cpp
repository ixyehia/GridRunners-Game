#include "SaveGridAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include <fstream>

SaveGridAction::SaveGridAction(ApplicationManager* pApp)
	: Action(pApp), isCancelled(false)
{
}

SaveGridAction::~SaveGridAction()
{
}

void SaveGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	isCancelled = false;
	pOut->PrintMessage("Save Grid: Enter file name (e.g., grid1.txt) or ESC to cancel:");
	filename = pIn->GetSrting(pOut);

	if (filename.empty())
	{
		isCancelled = true;
		pOut->PrintMessage("Save Grid action cancelled.");
		return;
	}

	pOut->ClearStatusBar();
}

void SaveGridAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	ofstream OutFile(filename);
	if (!OutFile.is_open())
	{
		pGrid->PrintErrorMessage("Error: Could not create or open file '" + filename + "'! Click to continue...");
		return;
	}

	OutFile << pGrid->GetElevatorsCount() << endl;
	pGrid->SaveAll(OutFile, ELEVATOR);

	OutFile << pGrid->GetCardsCount() << endl;
	pGrid->SaveAll(OutFile, CARD);

	OutFile.close();
	pOut->PrintMessage("Grid saved successfully to '" + filename + "'.");
}
