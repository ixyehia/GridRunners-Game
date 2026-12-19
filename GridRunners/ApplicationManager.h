#pragma once

#include "DEFS.h"
#include "UI_Info.h"

class Input;
class Output;
class Grid;

// Main class that manages execution and user action dispatch in GridRunners.
class ApplicationManager
{
    Grid* pGrid;   // Pointer to the Grid
    Input* pIn;     // Pointer to Input handler
    Output* pOut;   // Pointer to Output handler

public:
    ApplicationManager();
    ~ApplicationManager();



    // Interface Management
    Input* GetInput() const;
    Output* GetOutput() const;
    Grid* GetGrid() const;
    void UpdateInterface() const;

    // Action Execution Flow
    ActionType GetUserAction() const;
    void ExecuteAction(ActionType ActType);
};
