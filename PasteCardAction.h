#pragma once

#include "Action.h"
#include "CellPosition.h"

// Mostafa (Bonus): Design Mode action to paste the clipboard Card once into a destination cell
class PasteCardAction : public Action
{
	CellPosition destPos;
	bool isCancelled;

public:
	PasteCardAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;
	virtual void CancelAction();

	virtual ~PasteCardAction();
};
