#pragma once

#include "Action.h"

// Mostafa: Switches application from Design Mode to Play Mode and initializes a fresh match
class SwitchToPlayModeAction : public Action
{
public:
	SwitchToPlayModeAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;

	virtual ~SwitchToPlayModeAction();
};
