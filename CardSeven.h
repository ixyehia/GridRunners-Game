#pragma once

#include "Card.h"

// CardSeven (Bonus): Swaps the grid position of the landing GridRunner with the next GridRunner in turn.
class CardSeven : public Card
{
public:
    CardSeven(const CellPosition & pos);
    virtual ~CardSeven();

    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
