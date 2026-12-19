#pragma once

#include "Card.h"

// CardNine (Bonus): Steals 10% of coins from all competing GridRunners on the grid.
class CardNine : public Card
{
public:
    CardNine(const CellPosition & pos);
    virtual ~CardNine();

    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
