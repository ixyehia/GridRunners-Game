#include "AddElevatorAction.h"

#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"

AddElevatorAction::AddElevatorAction(ApplicationManager *pApp) : Action(pApp)
{
    actualNumberOftargetPositions = 0;
    isCancelled = false;
}

AddElevatorAction::~AddElevatorAction()
{
}

// Reads a valid cell (Rows 2..8, empty, not duplicated) or handles Cancel icon
void AddElevatorAction::getValidCell(CellPosition& pos, bool isTargetCellElevator)
{
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    while (true)
    {
        int x = -1, y = -1;
        pIn->GetPointClicked(x, y);

        if (pIn->IsCancel(x, y))
        {
            CancelAction();
            return;
        }

        CellPosition p = pIn->GetCellFromPixels(x, y);

        // 1. General grid bounds validation
        if (!p.IsValidCell())
        {
            pOut->PrintMessage("Error: Click is outside the grid! Click a valid cell or Cancel icon...");
            continue;
        }

        // 2. Row Restriction Rule: cannot be on Row 1 (vCell=8, cells 1..11) or Row 9 (vCell=0, cells 89..99)
        if (p.VCell() == 0 || p.VCell() == NumVerticalCells - 1)
        {
            pOut->PrintMessage("Error: Elevator cannot be placed on Row 1 or Row 9! Click Rows 2-8 or Cancel icon...");
            continue;
        }

        // 3. Cell Restriction Rule: cannot already contain another GameObject
        if (pGrid->GetGameObject(p) != NULL)
        {
            pOut->PrintMessage("Error: Cell already contains a GameObject! Click an empty cell or Cancel icon...");
            continue;
        }

        // 4. Target-specific validation: cannot target source cell or duplicate an existing target
        if (isTargetCellElevator)
        {
            if (p.GetCellNum() == startPos.GetCellNum())
            {
                pOut->PrintMessage("Error: Target cannot be the source cell itself! Click another cell or Cancel icon...");
                continue;
            }

            bool duplicate = false;
            for (int k = 0; k < actualNumberOftargetPositions; k++)
            {
                if (targetPositions[k].GetCellNum() == p.GetCellNum())
                {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate)
            {
                pOut->PrintMessage("Error: Target cell already chosen! Click a different cell or Cancel icon...");
                continue;
            }
        }

        pos = p;
        return;
    }
}

void AddElevatorAction::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    isCancelled = false;
    actualNumberOftargetPositions = 0;

    // 1. Read source cell position
    pOut->PrintMessage("New Elevator: Click on its Source Cell (Rows 2-8) or Cancel icon...");
    getValidCell(startPos, false);
    if (isCancelled)
        return;

    // 2. Read number of connected exit target elevators (1 to 4)
    pOut->PrintMessage("Enter number of connected target exit elevators (1 to 4) or ESC to cancel:");
    int numTargets = 0;
    while (true)
    {
        int st = pIn->ReadIntStatus(pOut, numTargets);
        if (st == -1)
        {
            CancelAction();
            return;
        }
        if (st == 1 && numTargets >= 1 && numTargets <= 4)
            break;
        pOut->PrintMessage("Invalid number! Enter 1 to 4 (or ESC to cancel):");
    }

    // 3. Read target cell position for each connected elevator
    for (int i = 0; i < numTargets; i++)
    {
        pOut->PrintMessage("Click on Target Exit Elevator #" + to_string(i + 1) + " (or Cancel icon)...");
        CellPosition targetPos;
        getValidCell(targetPos, true);
        if (isCancelled)
            return;

        targetPositions[actualNumberOftargetPositions++] = targetPos;
    }

    pOut->ClearStatusBar();
}

void AddElevatorAction::Execute()
{
    ReadActionParameters();
    if (isCancelled)
        return;

    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();

    Elevator* pSourceElevator = new Elevator(startPos);
    if (!pGrid->AddObjectToCell(pSourceElevator))
    {
        delete pSourceElevator;
        pGrid->PrintErrorMessage("Error: Could not add source elevator! Click to continue...");
        return;
    }

    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        Elevator* pTargetElevator = new Elevator(targetPositions[i]);
        Cell* targetCell = pGrid->AddObjectToCell(pTargetElevator);
        if (targetCell)
        {
            pSourceElevator->AddTargetElevatorCell(targetCell);
        }
        else
        {
            delete pTargetElevator;
        }
    }

    // Connect every elevator in the group to all other elevators in the group
    pSourceElevator->formElevatorsGroup();
    pOut->PrintMessage("Elevator group added successfully.");
}

void AddElevatorAction::CancelAction()
{
    isCancelled = true;
    pManager->GetOutput()->PrintMessage("Add Elevator action cancelled.");
}
