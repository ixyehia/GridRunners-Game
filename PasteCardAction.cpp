#include "PasteCardAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

PasteCardAction::PasteCardAction(ApplicationManager* pApp)
	: Action(pApp), isCancelled(false)
{
}

PasteCardAction::~PasteCardAction()
{
}

void PasteCardAction::CancelAction()
{
	isCancelled = true;
	pManager->GetGrid()->RestoreCutCard();
	pManager->GetOutput()->PrintMessage("Paste Card action cancelled.");
}

void PasteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	isCancelled = false;

	if (pGrid->GetClipboard() == NULL)
	{
		isCancelled = true;
		pOut->PrintMessage("Error: Clipboard is empty! Copy or Cut a card first.");
		return;
	}

	pOut->PrintMessage("Paste Card: Click on the destination cell (2 to 98) or Cancel icon...");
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
			pOut->PrintMessage("Error: Destination is outside the grid! Click another cell or Cancel icon...");
			continue;
		}

		int cellNum = pos.GetCellNum();
		if (cellNum == 1 || cellNum == NumVerticalCells * NumHorizontalCells)
		{
			pOut->PrintMessage("Error: Card cannot be pasted on Cell 1 or Cell 99! Click another cell or Cancel icon...");
			continue;
		}

		if (pGrid->GetGameObject(pos) != NULL)
		{
			pOut->PrintMessage("Error: Destination cell is occupied! Click an empty cell or Cancel icon...");
			continue;
		}

		destPos = pos;
		pOut->ClearStatusBar();
		return;
	}
}

void PasteCardAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	Card* pClipboardCard = pGrid->GetClipboard();
	if (!pClipboardCard)
		return;

	Card* pPastedCard = pClipboardCard->Clone(destPos);
	if (pGrid->AddObjectToCell(pPastedCard))
	{
		pGrid->ConsumeClipboard(); // One-time paste
		pOut->PrintMessage("Card pasted successfully to cell " + to_string(destPos.GetCellNum()) + ".");
	}
	else
	{
		delete pPastedCard;
		pOut->PrintMessage("Error: Could not paste card into selected cell.");
	}
}
