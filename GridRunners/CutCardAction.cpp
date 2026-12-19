#include "CutCardAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

CutCardAction::CutCardAction(ApplicationManager* pApp)
	: Action(pApp), isCancelled(false)
{
}

CutCardAction::~CutCardAction()
{
}

void CutCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	isCancelled = false;
	pOut->PrintMessage("Cut Card: Click on the source cell (or Cancel icon)...");

	int x = -1, y = -1;
	pIn->GetPointClicked(x, y);

	if (pIn->IsCancel(x, y))
	{
		isCancelled = true;
		pOut->PrintMessage("Cut Card action cancelled.");
		return;
	}

	CellPosition pos = pIn->GetCellFromPixels(x, y);
	if (!pos.IsValidCell() || pGrid->HasCard(pos) == NULL)
	{
		isCancelled = true;
		pOut->PrintMessage("Error: Selected cell does not contain a Card. Cut cancelled.");
		return;
	}

	sourcePos = pos;
	pOut->ClearStatusBar();
}

void CutCardAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	Card* pCard = pGrid->HasCard(sourcePos);
	if (!pCard)
		return;

	pGrid->RemoveObjectFromCell(sourcePos);
	pGrid->SetClipboard(pCard, true);
	pOut->PrintMessage("Card " + to_string(pCard->GetCardNumber()) + " cut to clipboard.");
}
