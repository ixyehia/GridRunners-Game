#include "Elevator.h"
#include "Player.h"
#include <cstdlib>

Elevator::Elevator(const CellPosition& elevatorPos)
    : GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    for (int i = 0; i < 4; i++)
    {
        targetElevatorsCells[i] = NULL;
        loadedTargetNums[i] = -1;
    }
    actualNumofConnectedElevators = 0;
    loadedTargetCount = 0;
    groupNo = 0;
    gameObjectCell = NULL;
} 

Elevator::~Elevator()
{
    delete[] targetElevatorsCells;
    targetElevatorsCells = NULL;
}

void Elevator::Draw(Output* pOut) const
{
    if (!pOut)
        return;
    if (gameObjectCell)
        pOut->DrawElevator(gameObjectCell->GetCellPosition());
    else
        pOut->DrawElevator(position);
}

// Connects every target elevator in the group to the source and to all other targets
void Elevator::formElevatorsGroup()
{
    if (!gameObjectCell)
        return;

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        Cell* targetCell = targetElevatorsCells[i];
        if (!targetCell)
            continue;

        Elevator* pTargetElev = targetCell->HasElevator();
        if (!pTargetElev)
            continue;

        pTargetElev->AddTargetElevatorCell(gameObjectCell);
        for (int j = 0; j < actualNumofConnectedElevators; j++)
        {
            if (i != j && targetElevatorsCells[j] != NULL)
            {
                pTargetElev->AddTargetElevatorCell(targetElevatorsCells[j]);
            }
        }
    }
}

// Yassin: Apply Elevator effect (random connected exit + Downward Bypass Fee Rule)
void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    if (!pGrid || !pPlayer || !pPlayer->GetCell())
        return;

    // 1- Print message and wait for mouse click
    pGrid->PrintErrorMessage("You have reached an Elevator. Click to continue ...");

    if (actualNumofConnectedElevators <= 0 || targetElevatorsCells == NULL)
    {
        pGrid->PrintErrorMessage("This elevator has no connected exit elevators. Click to continue ...");
        return;
    }

    // 2- Randomly pick one connected exit elevator
    int randomIndex = rand() % actualNumofConnectedElevators;
    Cell* targetCell = targetElevatorsCells[randomIndex];
    if (!targetCell)
        return;

    CellPosition currentPos = pPlayer->GetCell()->GetCellPosition();
    CellPosition targetPos = targetCell->GetCellPosition();
    int currentCellNum = currentPos.GetCellNum();
    int targetCellNum = targetPos.GetCellNum();

    // 3- Downward Bypass Fee Rule: allow paying 20 coins to cancel downward elevator move
    if (targetCellNum < currentCellNum)
    {
        if (pPlayer->GetWallet() >= 20)
        {
            Input* pIn = pGrid->GetInput();
            Output* pOut = pGrid->GetOutput();
            string prompt = "Downward elevator to cell " + to_string(targetCellNum) +
                            "! Pay 20 coins to cancel move and stay? (y/n)";
            char choice = pIn->GetYesNo(pOut, prompt);

            if (choice == 'y')
            {
                pPlayer->SetWallet(pPlayer->GetWallet() - 20);
                pPlayer->IncrementCancelledTurns();
                pGrid->PrintErrorMessage("Paid 20 coins to cancel downward elevator. Remaining at cell " +
                                         to_string(currentCellNum) + ". Click to continue ...");
                return;
            }
        }
        else
        {
            pGrid->PrintErrorMessage("Downward elevator to cell " + to_string(targetCellNum) +
                                     "! Not enough coins (need 20) to bypass. Click to continue ...");
        }
    }
    else
    {
        pGrid->PrintErrorMessage("Elevator taking you to cell " + to_string(targetCellNum) +
                                 "! Click to continue ...");
    }

    // 4- Move player to the chosen exit elevator cell
    pGrid->UpdatePlayerCell(pPlayer, targetPos);
    pPlayer->SetStepCount(targetCellNum);
}
int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

const Cell** Elevator::getTargetElevatorsCells() const
{
    return (const Cell**)targetElevatorsCells;
}

void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (!c || c == gameObjectCell || actualNumofConnectedElevators >= 4)
        return;

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == c)
            return;
    }

    targetElevatorsCells[actualNumofConnectedElevators++] = c;
}

int Elevator::getLoadedTargetCount() const
{
    return loadedTargetCount;
}

int Elevator::getLoadedTargetNum(int index) const
{
    if (index < 0 || index >= loadedTargetCount)
        return -1;
    return loadedTargetNums[index];
}

void Elevator::RemoveTargetElevatorCell(Cell* c)
{
    if (!c || !targetElevatorsCells)
        return;

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == c)
        {
            for (int j = i; j < actualNumofConnectedElevators - 1; j++)
                targetElevatorsCells[j] = targetElevatorsCells[j + 1];
            targetElevatorsCells[actualNumofConnectedElevators - 1] = NULL;
            actualNumofConnectedElevators--;
            i--;
        }
    }
}

void Elevator::Save(ofstream & OutFile)
{
    OutFile << position.GetCellNum() << " " << actualNumofConnectedElevators;
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i])
            OutFile << " " << targetElevatorsCells[i]->GetCellPosition().GetCellNum();
    }
    OutFile << endl;
}

void Elevator::Load(ifstream & InFile)
{
    loadedTargetCount = 0;
    int count = 0;
    if (!(InFile >> count))
        return;

    if (count < 0) count = 0;
    if (count > 4) count = 4;

    for (int i = 0; i < count; i++)
    {
        int targetCellNum = -1;
        if (InFile >> targetCellNum)
        {
            loadedTargetNums[loadedTargetCount++] = targetCellNum;
        }
    }
}
