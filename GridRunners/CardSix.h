#pragma once

#include "Card.h"

// CardSix: Moves the landing GridRunner backward by a specified step count.
class CardSix : public Card
{
    int stepCount;

public:
    CardSix(const CellPosition & pos);
    virtual ~CardSix();

    virtual bool ReadCardParameters(Grid * pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
