#pragma once

#include "Action.h"

// Mostafa: Switches application from Play Mode back to Design Mode and cleans up the play session
class SwitchToDesignModeAction : public Action
{
public:
	SwitchToDesignModeAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~SwitchToDesignModeAction();
};
