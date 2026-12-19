#include "CardTwo.h"

// Yehia
CardTwo::CardTwo(const CellPosition & pos) : Card(pos), walletAmount(0)
{
    cardNumber = 2;
}

CardTwo::~CardTwo()
{
}

bool CardTwo::ReadCardParameters(Grid * pGrid)
{
    int val = ReadPositiveInt(pGrid,
        "New CardTwo: Enter amount of bonus coins to add to landing player...",
        "Invalid amount! Enter a positive integer value...");
    if (val == -1)
        return false;
    walletAmount = val;
    return true;
}

void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 2. Click to continue ...");
    pPlayer->SetWallet(pPlayer->GetWallet() + walletAmount);
    pGrid->PrintErrorMessage("Card 2 executed: Added " + to_string(walletAmount) + " coins to your wallet.");
}

void CardTwo::Save(ofstream & OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << walletAmount << endl;
}

void CardTwo::Load(ifstream & InFile)
{
    InFile >> walletAmount;
}

Card* CardTwo::Clone(const CellPosition& newPos) const
{
    CardTwo* pCopy = new CardTwo(newPos);
    pCopy->walletAmount = walletAmount;
    return pCopy;
}
