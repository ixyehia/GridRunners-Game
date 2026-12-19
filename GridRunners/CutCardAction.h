#pragma once

#include "Action.h"
#include "CellPosition.h"

// Mostafa (Bonus): Design Mode action to cut a Card from its source cell into the Grid clipboard
class CutCardAction : public Action
{
	CellPosition sourcePos;
	bool isCancelled;

public:
	CutCardAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~CutCardAction();
};
