#pragma once

#include "Action.h"

// Mostafa: Design Mode action to load a previously saved Grid file
class OpenGridAction : public Action
{
	string filename;
	bool isCancelled;

public:
	OpenGridAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~OpenGridAction();
};
