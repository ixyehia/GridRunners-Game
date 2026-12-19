#pragma once

#include "Card.h"

// CardFive: Moves the landing GridRunner forward by a specified step count.
class CardFive : public Card
{
    int stepCount;

public:
    CardFive(const CellPosition & pos);
    virtual ~CardFive();

    virtual bool ReadCardParameters(Grid * pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
