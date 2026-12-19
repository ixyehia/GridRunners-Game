#pragma once

#include "Action.h"

// Mostafa: Design Mode action to save all Elevators and Cards to a text file
class SaveGridAction : public Action
{
	string filename;
	bool isCancelled;

public:
	SaveGridAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~SaveGridAction();
};
