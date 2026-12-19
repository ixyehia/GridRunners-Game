#include "OpenGridAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"
#include "CardNine.h"
#include <fstream>

OpenGridAction::OpenGridAction(ApplicationManager* pApp)
	: Action(pApp), isCancelled(false)
{
}

OpenGridAction::~OpenGridAction()
{
}

void OpenGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	isCancelled = false;
	pOut->PrintMessage("Open Grid: Enter file name to load (or ESC to cancel):");
	filename = pIn->GetSrting(pOut);

	if (filename.empty())
	{
		isCancelled = true;
		pOut->PrintMessage("Open Grid action cancelled.");
		return;
	}

	pOut->ClearStatusBar();
}

void OpenGridAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	ifstream InFile(filename);
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage("Error: Could not open file '" + filename + "'! Click to continue...");
		return;
	}

	int maxCells = NumVerticalCells * NumHorizontalCells;
	int nElevators = -1;
	if (!(InFile >> nElevators) || nElevators < 0 || nElevators > maxCells)
	{
		InFile.close();
		pGrid->PrintErrorMessage("Error: Invalid grid file format! Click to continue...");
		return;
	}

	// Clear existing grid objects, clipboard, and reset players before loading
	pGrid->ClearGrid();

	// 1. Read and place all Elevators
	for (int i = 0; i < nElevators; i++)
	{
		int elevCellNum = -1;
		if (!(InFile >> elevCellNum))
			break;

		CellPosition pos = CellPosition::GetCellPositionFromNum(elevCellNum);
		Elevator* pElev = new Elevator(pos);
		pElev->Load(InFile);

		bool validRow = pos.IsValidCell() && pos.VCell() != 0 && pos.VCell() != NumVerticalCells - 1;
		if (!validRow || !pGrid->AddObjectToCell(pElev))
		{
			delete pElev;
		}
	}

	// Resolve target cell pointers after all Elevators are placed
	pGrid->ResolveLoadedElevators();

	// 2. Read and place all Cards
	int nCards = 0;
	bool skippedUnsupported = false;
	if (InFile >> nCards && nCards >= 0 && nCards <= maxCells)
	{
		for (int i = 0; i < nCards; i++)
		{
			int cardType = 0, cardCellNum = -1;
			if (!(InFile >> cardType >> cardCellNum))
				break;

			CellPosition pos = CellPosition::GetCellPositionFromNum(cardCellNum);
			Card* pCard = NULL;
			switch (cardType)
			{
			case 1: pCard = new CardOne(pos);   break;
			case 2: pCard = new CardTwo(pos);   break;
			case 3: pCard = new CardThree(pos); break;
			case 4: pCard = new CardFour(pos);  break;
			case 5: pCard = new CardFive(pos);  break;
			case 6: pCard = new CardSix(pos);   break;
			case 7: pCard = new CardSeven(pos); break;
			case 9: pCard = new CardNine(pos);  break;
			}

			if (pCard)
			{
				pCard->Load(InFile);
				bool validCell = pos.IsValidCell() && cardCellNum != 1 && cardCellNum != maxCells;
				if (!validCell || !pGrid->AddObjectToCell(pCard))
				{
					delete pCard;
				}
			}
			else
			{
				string skip;
				getline(InFile, skip);
				skippedUnsupported = true;
			}
		}
	}

	InFile.close();
	if (skippedUnsupported)
		pOut->PrintMessage("Grid loaded from '" + filename + "' (unsupported card types were skipped).");
	else
		pOut->PrintMessage("Grid loaded successfully from '" + filename + "'.");
}
