#pragma once

#include "Action.h"

// Yassin: Play Mode action that resets all players' positions, wallets, and turns back to Player 0
class NewGameAction : public Action
{
public:
	NewGameAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~NewGameAction();
};
