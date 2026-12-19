#include "ApplicationManager.h"
#include "Grid.h"

#include <cstdlib>
#include <ctime>

// Actions Includes
#include "AddElevatorAction.h"
#include "AddCardAction.h"
#include "CopyCardAction.h"
#include "CutCardAction.h"
#include "PasteCardAction.h"
#include "DeleteGameObjectAction.h"
#include "SaveGridAction.h"
#include "OpenGridAction.h"
#include "SwitchToPlayModeAction.h"
#include "SwitchToDesignModeAction.h"
#include "RollDiceAction.h"
#include "InputDiceValueAction.h"
#include "NewGameAction.h"


ApplicationManager::ApplicationManager()
{
    srand((unsigned int)time(NULL));
    pOut = new Output();
    pIn = pOut->CreateInput();
    pGrid = new Grid(pIn, pOut);
}

ApplicationManager::~ApplicationManager()
{
    delete pGrid;
}

Input* ApplicationManager::GetInput() const
{
    return pIn;
}
Output* ApplicationManager::GetOutput() const
{
    return pOut;
}

Grid* ApplicationManager::GetGrid() const
{
    return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
    pGrid->UpdateInterface();
}

ActionType ApplicationManager::GetUserAction() const
{
    return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
    // If a Cut card was not followed by Paste, return it to its source cell before any other action
    if (ActType != PASTE_CARD && ActType != EMPTY && ActType != GRID_AREA && ActType != STATUS)
    {
        pGrid->RestoreCutCard();
    }

    Action* pAct = NULL;

    switch (ActType)
    {
    case ADD_ELEVATOR:
        pAct = new AddElevatorAction(this);
        break;

    case ADD_CARD:
        pAct = new AddCardAction(this);
        break;

    case COPY_CARD:
        pAct = new CopyCardAction(this);
        break;

    case CUT_CARD:
        pAct = new CutCardAction(this);
        break;

    case PASTE_CARD:
        pAct = new PasteCardAction(this);
        break;

    case EDIT_CARD:
        pOut->PrintMessage("Edit Card action is not enabled in this version.");
        return;

    case DELETE_OBJECT:
        pAct = new DeleteGameObjectAction(this);
        break;

    case SAVE_GRID:
        pAct = new SaveGridAction(this);
        break;

    case OPEN_GRID:
        pAct = new OpenGridAction(this);
        break;

    case TO_PLAY_MODE:
        pAct = new SwitchToPlayModeAction(this);
        break;

    case TO_DESIGN_MODE:
        pAct = new SwitchToDesignModeAction(this);
        break;

    case ROLL_DICE:
        pAct = new RollDiceAction(this);
        break;

    case INPUT_DICE_VALUE:
        pAct = new InputDiceValueAction(this);
        break;

    case NEW_GAME:
        pAct = new NewGameAction(this);
        break;

    case EXIT:
        break;

    case STATUS:
        return;
    }

    if (pAct != NULL)
    {
        pAct->Execute();
        delete pAct;
        pAct = NULL;
    }
}
