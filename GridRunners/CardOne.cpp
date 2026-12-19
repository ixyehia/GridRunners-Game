#include "CardOne.h"

CardOne::CardOne(const CellPosition & pos) : Card(pos), walletAmount(0)
{
    cardNumber = 1;
}

CardOne::~CardOne()
{
}

bool CardOne::ReadCardParameters(Grid * pGrid)
{
    int val = ReadPositiveInt(pGrid,
        "New CardOne: Enter amount of coins to deduct from landing player...",
        "Invalid amount! Enter a positive integer value...");
    if (val == -1)
        return false;
    walletAmount = val;
    return true;
}

void CardOne::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 1. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    pPlayer->SetWallet(currentWallet - walletAmount);
    int actualDeducted = currentWallet - pPlayer->GetWallet();
    pGrid->PrintErrorMessage("Card 1 executed: Deducted " + to_string(actualDeducted) + " coins from your wallet.");
}

void CardOne::Save(ofstream & OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << walletAmount << endl;
}

void CardOne::Load(ifstream & InFile)
{
    InFile >> walletAmount;
}

Card* CardOne::Clone(const CellPosition& newPos) const
{
    CardOne* pCopy = new CardOne(newPos);
    pCopy->walletAmount = walletAmount;
    return pCopy;
}
