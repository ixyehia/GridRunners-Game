#include "CardSix.h"

// Yehia
CardSix::CardSix(const CellPosition & pos) : Card(pos), stepCount(0)
{
    cardNumber = 6;
}

CardSix::~CardSix()
{
}

bool CardSix::ReadCardParameters(Grid * pGrid)
{
    int val = ReadPositiveInt(pGrid,
        "New CardSix: Enter number of steps to move backward...",
        "Invalid step count! Enter a positive integer value...");
    if (val == -1)
        return false;
    stepCount = val;
    return true;
}

void CardSix::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 6: Moving backward " + to_string(stepCount) + " steps. Click to continue ...");
    MovePlayerBySteps(pGrid, pPlayer, -stepCount);
}

void CardSix::Save(ofstream & OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << stepCount << endl;
}

void CardSix::Load(ifstream & InFile)
{
    InFile >> stepCount;
}

Card* CardSix::Clone(const CellPosition& newPos) const
{
    CardSix* pCopy = new CardSix(newPos);
    pCopy->stepCount = stepCount;
    return pCopy;
}
