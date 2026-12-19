#pragma once

#include "Action.h"
#include "CellPosition.h"

// Mostafa (Bonus): Design Mode action to copy a Card and its parameters to the Grid clipboard
class CopyCardAction : public Action
{
	CellPosition sourcePos;
	bool isCancelled;

public:
	CopyCardAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~CopyCardAction();
};
