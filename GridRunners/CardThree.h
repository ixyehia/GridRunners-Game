#pragma once

#include "Card.h"

// CardThree: Forces the landing GridRunner to lose their next 2 execution turns.
class CardThree : public Card
{
public:
    CardThree(const CellPosition & pos);
    virtual ~CardThree();

    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
