#include "CardThree.h"

// Yehia
CardThree::CardThree(const CellPosition & pos) : Card(pos)
{
    cardNumber = 3;
}

CardThree::~CardThree()
{
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 3: You will lose your next 2 turns! Click to continue ...");
    pPlayer->AddBannedTurns(2);
}

Card* CardThree::Clone(const CellPosition& newPos) const
{
    return new CardThree(newPos);
}
