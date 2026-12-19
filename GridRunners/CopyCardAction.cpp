#include "CopyCardAction.h"

#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"

CopyCardAction::CopyCardAction(ApplicationManager* pApp)
	: Action(pApp), isCancelled(false)
{
}

CopyCardAction::~CopyCardAction()
{
}

void CopyCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	isCancelled = false;
	pOut->PrintMessage("Copy Card: Click on the source cell (or Cancel icon)...");

	int x = -1, y = -1;
	pIn->GetPointClicked(x, y);

	if (pIn->IsCancel(x, y))
	{
		isCancelled = true;
		pOut->PrintMessage("Copy Card action cancelled.");
		return;
	}

	CellPosition pos = pIn->GetCellFromPixels(x, y);
	if (!pos.IsValidCell() || pGrid->HasCard(pos) == NULL)
	{
		isCancelled = true;
		pOut->PrintMessage("Error: Selected cell does not contain a Card. Copy cancelled.");
		return;
	}

	sourcePos = pos;
	pOut->ClearStatusBar();
}

void CopyCardAction::Execute()
{
	ReadActionParameters();
	if (isCancelled)
		return;

	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();

	Card* pCard = pGrid->HasCard(sourcePos);
	if (!pCard)
		return;

	pGrid->SetClipboard(pCard->Clone(sourcePos), false);
	pOut->PrintMessage("Card " + to_string(pCard->GetCardNumber()) + " copied to clipboard.");
}
