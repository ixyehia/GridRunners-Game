#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"
#include "CardNine.h"

// Yehia
AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{
	cardNumber = -1;
	isCancelled = false;
}

AddCardAction::~AddCardAction()
{
}

// Yehia: Reads a valid empty grid cell (2..98) or handles Cancel icon click
void AddCardAction::getValidCell(CellPosition& pos)
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("New Card: Click on card cell (2 to 98) or click Cancel icon...");
	while (true)
	{
		int x = -1, y = -1;
		pIn->GetPointClicked(x, y);

		if (pIn->IsCancel(x, y))
		{
			CancelAction();
			return;
		}

		CellPosition p = pIn->GetCellFromPixels(x, y);
		if (!p.IsValidCell())
		{
			pOut->PrintMessage("Error: Card cannot be placed outside the grid! Click another cell or Cancel icon...");
			continue;
		}

		int cellNum = p.GetCellNum();
		if (cellNum == 1 || cellNum == NumVerticalCells * NumHorizontalCells)
		{
			pOut->PrintMessage("Error: Card cannot be placed on Cell 1 or Cell 99! Click another cell or Cancel icon...");
			continue;
		}

		if (pGrid->GetGameObject(p) != NULL)
		{
			pOut->PrintMessage("Error: Cell already contains another GameObject! Click another cell or Cancel icon...");
			continue;
		}

		pos = p;
		pOut->ClearStatusBar();
		return;
	}
}

// Yehia
void AddCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	// Step 1 (PDF p.9): Type card number
	pOut->PrintMessage("Type card number (1-6, 7, 9) or 0 / ESC to cancel:");
	int num = -1;
	while (true)
	{
		int st = pIn->ReadIntStatus(pOut, num);
		if (st == -1 || (st == 1 && num == 0))
		{
			CancelAction();
			return;
		}
		if (st == 1 && ((num >= 1 && num <= 6) || num == 7 || num == 9))
			break;
		pOut->PrintMessage("Invalid Card Number! Type 1-6, 7, 9 (or 0 / ESC to cancel):");
	}

	cardNumber = num;

	// Step 2 (PDF p.9): Click on card cell (supports Cancel icon)
	getValidCell(cardPosition);
}

// Yehia
void AddCardAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Card * pCard = NULL;
	switch (cardNumber)
	{
	case 1: pCard = new CardOne(cardPosition);   break;
	case 2: pCard = new CardTwo(cardPosition);   break;
	case 3: pCard = new CardThree(cardPosition); break;
	case 4: pCard = new CardFour(cardPosition);  break;
	case 5: pCard = new CardFive(cardPosition);  break;
	case 6: pCard = new CardSix(cardPosition);   break;
	case 7: pCard = new CardSeven(cardPosition); break;
	case 9: pCard = new CardNine(cardPosition);  break;
	}

	if (pCard)
	{
		Grid* pGrid = pManager->GetGrid();
		if (!pCard->ReadCardParameters(pGrid))
		{
			delete pCard;
			CancelAction();
			return;
		}

		if (!pGrid->AddObjectToCell(pCard))
		{
			delete pCard;
			pGrid->PrintErrorMessage("Error: Cell already contains an object! Click to continue...");
		}
	}
}

void AddCardAction::CancelAction()
{
	isCancelled = true;
	pManager->GetOutput()->PrintMessage("Add Card action cancelled.");
}
