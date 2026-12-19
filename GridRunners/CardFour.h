#pragma once

#include "Card.h"

// CardFour: Grants the landing GridRunner an immediate additional execution turn.
class CardFour : public Card
{
public:
    CardFour(const CellPosition & pos);
    virtual ~CardFour();

    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
