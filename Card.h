#pragma once

#include "GameObject.h"
#include "Player.h"

// Base Abstract Class for Program Cards
class Card : public GameObject
{
protected:
	int cardNumber; // Card number (1..6, 7, 9)

	// Shared helpers to avoid duplicate parameter validation and movement logic across cards
	int ReadPositiveInt(Grid* pGrid, const string& prompt, const string& errorMsg) const;
	void MovePlayerBySteps(Grid* pGrid, Player* pPlayer, int steps) const;

public:
	Card(const CellPosition & pos);
	virtual ~Card();

	void SetCardNumber(int cnum);
	int GetCardNumber() const;

	virtual void Draw(Output* pOut) const override;
	virtual bool ReadCardParameters(Grid * pGrid);

	virtual void Save(ofstream & OutFile) override;
	virtual void Load(ifstream & InFile) override;

	virtual Card* Clone(const CellPosition& newPos) const = 0;
};
