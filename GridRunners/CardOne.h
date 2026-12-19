#pragma once

#include "Card.h"

// CardOne: Deducts coins from the landing GridRunner's wallet.
class CardOne : public Card
{
    int walletAmount; // Amount of coins to decrease

public:
    CardOne(const CellPosition & pos);
    virtual ~CardOne();

    virtual bool ReadCardParameters(Grid * pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
