#pragma once

#include "Card.h"

// CardTwo: Adds bonus coins to the landing GridRunner's wallet.
class CardTwo : public Card
{
    int walletAmount; // Amount of coins to add

public:
    CardTwo(const CellPosition & pos);
    virtual ~CardTwo();

    virtual bool ReadCardParameters(Grid * pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
    virtual Card* Clone(const CellPosition& newPos) const override;
};
