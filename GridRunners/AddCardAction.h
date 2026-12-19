#pragma once

#include "Action.h"

class AddCardAction : public Action
{
	// [Action Parameters]
	int cardNumber;            // 1- the card number
	CellPosition cardPosition; // 2- cell position of the card
	bool isCancelled;          // Tracks whether user clicked Cancel icon

public:
	AddCardAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();
	void getValidCell(CellPosition& pos);
	virtual void Execute();
	virtual void CancelAction();
	virtual ~AddCardAction();
};
