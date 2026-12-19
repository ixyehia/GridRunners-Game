#pragma once

#include "Action.h"
#include "CellPosition.h"

// Yassin: Design Mode action to delete a GameObject (Card or Elevator) from a selected cell
class DeleteGameObjectAction : public Action
{
	CellPosition targetPos;
	bool isCancelled;

public:
	DeleteGameObjectAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;
	virtual void CancelAction();

	virtual ~DeleteGameObjectAction();
};
