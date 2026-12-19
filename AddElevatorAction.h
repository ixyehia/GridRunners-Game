#pragma once

#include "Action.h"
#include "CellPosition.h"

// Action class for adding an Elevator game object in Design Mode
class AddElevatorAction : public Action
{
    // Action parameters
    CellPosition startPos;           // Source cell position of the elevator
    CellPosition targetPositions[4]; // List of target connected exit elevators (1 to 4)
    int actualNumberOftargetPositions;
    bool isCancelled;

public:
    AddElevatorAction(ApplicationManager *pApp); // Constructor
    void getValidCell(CellPosition& pos, bool isTargetCellElevator);  //returns true if the cell passes all validation rules and sets pos.

    virtual void ReadActionParameters(); // Prompts user and reads elevator cell coordinates & target count
    virtual void Execute(); // Validates inputs, creates Elevator object, and adds it to the grid
    virtual void CancelAction();  //Cancel the add elevator action.
    virtual ~AddElevatorAction(); // Virtual Destructor
};
