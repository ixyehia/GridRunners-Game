#pragma once

#include "Action.h"

// Yassin: Play Mode action allowing a player to pay 5*t coins to choose dice value t (1..6)
class InputDiceValueAction : public Action
{
	int diceValue;
	bool canExecute;
	bool fallbackToRollDice;

public:
	InputDiceValueAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~InputDiceValueAction();
};
