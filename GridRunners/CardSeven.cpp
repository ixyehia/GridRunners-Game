#include "CardSeven.h"

// Yehia (Bonus)
CardSeven::CardSeven(const CellPosition & pos) : Card(pos)
{
    cardNumber = 7;
}

CardSeven::~CardSeven()
{
}

void CardSeven::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 7: Swapping positions with the next player! Click to continue ...");

    Player* pNext = pGrid->GetNextPlayer();
    if (!pNext || pNext == pPlayer)
        return;

    CellPosition currentPos = pPlayer->GetCell()->GetCellPosition();
    CellPosition nextPos = pNext->GetCell()->GetCellPosition();

    pGrid->UpdatePlayerCell(pPlayer, nextPos);
    pPlayer->SetStepCount(nextPos.GetCellNum());

    pGrid->UpdatePlayerCell(pNext, currentPos);
    pNext->SetStepCount(currentPos.GetCellNum());

    if (nextPos.GetCellNum() == NumVerticalCells * NumHorizontalCells)
    {
        pGrid->SetEndGame(true);
    }
}

Card* CardSeven::Clone(const CellPosition& newPos) const
{
    return new CardSeven(newPos);
}
