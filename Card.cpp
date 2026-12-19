#include "Card.h"

Card::Card(const CellPosition & pos) : GameObject(pos)
{
	cardNumber = 0;
}

Card::~Card()
{
}

void Card::SetCardNumber(int cnum)
{
	cardNumber = cnum;
}

int Card::GetCardNumber() const
{
	return cardNumber;
}

// Yehia
void Card::Draw(Output* pOut) const
{
	pOut->DrawCell(position, cardNumber);
}


bool Card::ReadCardParameters(Grid * pGrid)
{
	return true;
}

// Yehia: Default Save for cards with no extra parameters
void Card::Save(ofstream & OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void Card::Load(ifstream & InFile)
{
}

// Yehia: Helper to read and validate a strictly positive integer parameter (-1 if cancelled via ESC)
int Card::ReadPositiveInt(Grid* pGrid, const string& prompt, const string& errorMsg) const
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage(prompt + " (or ESC to cancel)");
	int val = 0;
	while (true)
	{
		int st = pIn->ReadIntStatus(pOut, val);
		if (st == -1)
			return -1;
		if (st == 1 && val > 0)
		{
			pOut->ClearStatusBar();
			return val;
		}
		pOut->PrintMessage(errorMsg + " (or ESC to cancel)");
	}
}

// Yehia: Helper for Card 5 (forward) and Card 6 (backward)
void Card::MovePlayerBySteps(Grid* pGrid, Player* pPlayer, int steps) const
{
	if (!pPlayer || !pPlayer->GetCell())
		return;

	CellPosition pos = pPlayer->GetCell()->GetCellPosition();
	pos.AddCellNum(steps);
	pGrid->UpdatePlayerCell(pPlayer, pos);
	pPlayer->SetStepCount(pos.GetCellNum());

	if (pos.GetCellNum() == NumVerticalCells * NumHorizontalCells)
	{
		pGrid->SetEndGame(true);
		return;
	}

	if (pPlayer->GetChainDepth() >= 10)
	{
		pGrid->PrintErrorMessage("Card chain limit reached! Stopping movement. Click to continue...");
		return;
	}

	GameObject* pObj = pPlayer->GetCell()->GetGameObject();
	if (pObj && pObj != this)
	{
		pPlayer->SetChainDepth(pPlayer->GetChainDepth() + 1);
		pObj->Apply(pGrid, pPlayer);
	}
}
