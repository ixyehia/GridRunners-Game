#include "CardFour.h"

// Yehia
CardFour::CardFour(const CellPosition & pos) : Card(pos)
{
    cardNumber = 4;
}

CardFour::~CardFour()
{
}

void CardFour::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 4: You got an extra turn! Click to continue ...");
    pPlayer->SetExtraTurn(true);
}

Card* CardFour::Clone(const CellPosition& newPos) const
{
    return new CardFour(newPos);
}
