#include "CardNine.h"

// Yehia (Bonus)
CardNine::CardNine(const CellPosition & pos) : Card(pos)
{
    cardNumber = 9;
}

CardNine::~CardNine()
{
}

void CardNine::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 9: Stealing 10% of coins from all opponents! Click to continue ...");

    int stolenTotal = pGrid->CollectPercentageFromOthers(pPlayer, 10);
    pPlayer->SetWallet(pPlayer->GetWallet() + stolenTotal);

    pGrid->PrintErrorMessage("Card 9 executed: Stole " + to_string(stolenTotal) + " coins from competing players!");
}

Card* CardNine::Clone(const CellPosition& newPos) const
{
    return new CardNine(newPos);
}
