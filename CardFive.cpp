#include "CardFive.h"

// Yehia
CardFive::CardFive(const CellPosition & pos) : Card(pos), stepCount(0)
{
    cardNumber = 5;
}

CardFive::~CardFive()
{
}

bool CardFive::ReadCardParameters(Grid * pGrid)
{
    int val = ReadPositiveInt(pGrid,
        "New CardFive: Enter number of steps to move forward...",
        "Invalid step count! Enter a positive integer value...");
    if (val == -1)
        return false;
    stepCount = val;
    return true;
}

void CardFive::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 5: Moving forward " + to_string(stepCount) + " steps. Click to continue ...");
    MovePlayerBySteps(pGrid, pPlayer, stepCount);
}

void CardFive::Save(ofstream & OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << stepCount << endl;
}

void CardFive::Load(ifstream & InFile)
{
    InFile >> stepCount;
}

Card* CardFive::Clone(const CellPosition& newPos) const
{
    CardFive* pCopy = new CardFive(newPos);
    pCopy->stepCount = stepCount;
    return pCopy;
}
