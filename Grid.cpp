#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pIn, Output * pOut) : pIn(pIn), pOut(pOut), currPlayerNumber(0), Clipboard(NULL), isCutClipboard(false), endGame(false), finalRoundTriggered(false)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j] = new Cell(i, j);
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i);
        PlayerList[i]->Draw(pOut);
    }
}

Grid::~Grid()
{
    delete pIn;
    delete pOut;

    if (Clipboard)
    {
        delete Clipboard;
        Clipboard = NULL;
    }

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            delete CellList[i][j]->GetGameObject();
            delete CellList[i][j];
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        delete PlayerList[i];
    }
}

Cell* Grid::AddObjectToCell(GameObject * pNewObject)
{
    if (!pNewObject) return NULL;
    CellPosition pos = pNewObject->GetPosition();
    if (pos.IsValidCell())
    {
        if (CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject))
        {
            pNewObject->SetCell(CellList[pos.VCell()][pos.HCell()]);
            return CellList[pos.VCell()][pos.HCell()];
        }
    }
    return NULL;
}

void Grid::RemoveObjectFromCell(const CellPosition & pos)
{
    if (pos.IsValidCell())
    {
        CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL);
    }
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
    if (!player || !newPosition.IsValidCell())
        return;

    Cell* oldCell = player->GetCell();
    player->ClearDrawing(pOut);

    if (oldCell)
    {
        // Restore underlying cell/card/elevator graphics and any remaining players on oldCell
        oldCell->DrawCellOrCard(pOut);
        oldCell->DrawElevator(pOut);
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            if (PlayerList[i] != player && PlayerList[i]->GetCell() == oldCell)
            {
                PlayerList[i]->Draw(pOut);
            }
        }
    }

    Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()];
    player->SetCell(newCell);
    player->Draw(pOut);
}

Input* Grid::GetInput() const { return pIn; }
Output* Grid::GetOutput() const { return pOut; }

void Grid::SetClipboard(Card * card, bool isCut)
{
    if (Clipboard != NULL && Clipboard != card)
    {
        if (isCutClipboard)
            RestoreCutCard();
        else
            delete Clipboard;
    }
    Clipboard = card;
    isCutClipboard = (card != NULL && isCut);
}

Card* Grid::GetClipboard() const { return Clipboard; }
bool Grid::HasCutClipboard() const { return Clipboard != NULL && isCutClipboard; }

void Grid::RestoreCutCard()
{
    if (Clipboard != NULL && isCutClipboard)
    {
        CellPosition pos = Clipboard->GetPosition();
        if (AddObjectToCell(Clipboard))
        {
            if (pos.IsValidCell())
                CellList[pos.VCell()][pos.HCell()]->DrawCellOrCard(pOut);
        }
        else
        {
            delete Clipboard;
        }
        Clipboard = NULL;
        isCutClipboard = false;
    }
}

void Grid::ConsumeClipboard()
{
    if (Clipboard != NULL)
    {
        delete Clipboard;
        Clipboard = NULL;
    }
    isCutClipboard = false;
}

void Grid::ClearClipboard()
{
    SetClipboard(NULL, false);
}

void Grid::SetEndGame(bool endGame)
{
    if (!endGame)
    {
        this->finalRoundTriggered = false;
        this->endGame = false;
        return;
    }

    // Per Game Rules: the game does not end until all 4 players take their turns in the round
    this->finalRoundTriggered = true;
    if (currPlayerNumber == MaxPlayerCount - 1 && !PlayerList[currPlayerNumber]->HasExtraTurn())
    {
        this->endGame = true;
    }
}

bool Grid::GetEndGame() const { return endGame; }
bool Grid::IsFinalRound() const { return finalRoundTriggered; }

void Grid::AdvanceCurrentPlayer()
{
    // Yehia: Card 4 grants an immediate extra turn to the current player
    if (PlayerList[currPlayerNumber]->HasExtraTurn())
    {
        PlayerList[currPlayerNumber]->SetExtraTurn(false);
        return;
    }

    if (currPlayerNumber == MaxPlayerCount - 1 && finalRoundTriggered)
    {
        endGame = true;
    }

    currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
}

// Yehia
Player* Grid::GetNextPlayer() const
{
    return PlayerList[(currPlayerNumber + 1) % MaxPlayerCount];
}

// Yehia
int Grid::CollectPercentageFromOthers(Player* pReceiver, int percent)
{
    int totalCollected = 0;
    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (PlayerList[i] != pReceiver)
        {
            int wallet = PlayerList[i]->GetWallet();
            int stolen = (wallet * percent) / 100;
            PlayerList[i]->SetWallet(wallet - stolen);
            totalCollected += stolen;
        }
    }
    return totalCollected;
}

Player* Grid::GetCurrentPlayer() const
{
    return PlayerList[currPlayerNumber];
}

// Yassin: Resets all 4 players back to Cell 1 with full wallets and turn 0
void Grid::ResetPlayers()
{
    CellPosition startPos(NumVerticalCells - 1, 0);
    Cell* startCell = CellList[NumVerticalCells - 1][0];

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        UpdatePlayerCell(PlayerList[i], startPos);
        PlayerList[i]->Reset(startCell);
    }

    currPlayerNumber = 0;
    endGame = false;
    finalRoundTriggered = false;
}

// Yassin: Determines winning player among those reaching Cell 99 (max coins, then min steps)
Player* Grid::GetWinner() const
{
    Player* winner = NULL;
    int lastCell = NumVerticalCells * NumHorizontalCells;

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (PlayerList[i]->GetCell()->GetCellPosition().GetCellNum() == lastCell)
        {
            if (winner == NULL)
            {
                winner = PlayerList[i];
            }
            else if (PlayerList[i]->GetWallet() > winner->GetWallet())
            {
                winner = PlayerList[i];
            }
            else if (PlayerList[i]->GetWallet() == winner->GetWallet() &&
                     PlayerList[i]->GetActualSteps() < winner->GetActualSteps())
            {
                winner = PlayerList[i];
            }
        }
    }

    return winner;
}

void Grid::PrintWinnerMessage(bool alreadyOver)
{
    Player* winner = GetWinner();
    if (!winner)
        return;

    if (alreadyOver)
    {
        PrintErrorMessage("Game Over! Player " + to_string(winner->GetPlayerNum()) +
                          " already won (Coins: " + to_string(winner->GetWallet()) +
                          ", Steps: " + to_string(winner->GetActualSteps()) +
                          "). Click New Game or Switch to Design Mode.");
    }
    else
    {
        PrintErrorMessage("Congratulations! Player " + to_string(winner->GetPlayerNum()) +
                          " wins the game! (Coins: " + to_string(winner->GetWallet()) +
                          ", Steps: " + to_string(winner->GetActualSteps()) + ")");
    }
}

GameObject* Grid::GetGameObject(const CellPosition& pos) const
{
    if (!pos.IsValidCell())
        return NULL;
    return CellList[pos.VCell()][pos.HCell()]->GetGameObject();
}

void Grid::DetachElevatorFromGroups(const CellPosition& pos)
{
    if (!pos.IsValidCell())
        return;

    Cell* targetCell = CellList[pos.VCell()][pos.HCell()];
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            Elevator* pElev = CellList[i][j]->HasElevator();
            if (pElev)
            {
                pElev->RemoveTargetElevatorCell(targetCell);
            }
        }
    }
}

int Grid::GetElevatorsCount() const
{
    int count = 0;
    for (int i = NumVerticalCells - 1; i >= 0; i--)
        for (int j = 0; j < NumHorizontalCells; j++)
            if (CellList[i][j]->HasElevator() != NULL)
                count++;
    return count;
}

int Grid::GetCardsCount() const
{
    int count = 0;
    for (int i = NumVerticalCells - 1; i >= 0; i--)
        for (int j = 0; j < NumHorizontalCells; j++)
            if (CellList[i][j]->HasCard() != NULL)
                count++;
    return count;
}

void Grid::ClearGrid()
{
    ClearClipboard();

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            if (pObj)
            {
                CellList[i][j]->SetGameObject(NULL);
                delete pObj;
            }
        }
    }

    ResetPlayers();
}

void Grid::ResolveLoadedElevators()
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            Elevator* pElev = CellList[i][j]->HasElevator();
            if (pElev)
            {
                int count = pElev->getLoadedTargetCount();
                for (int k = 0; k < count; k++)
                {
                    CellPosition targetPos = CellPosition::GetCellPositionFromNum(pElev->getLoadedTargetNum(k));
                    if (targetPos.IsValidCell())
                    {
                        Cell* targetCell = CellList[targetPos.VCell()][targetPos.HCell()];
                        if (targetCell && targetCell->HasElevator() != NULL)
                        {
                            pElev->AddTargetElevatorCell(targetCell);
                        }
                    }
                }
            }
        }
    }
}

void Grid::SaveAll(ofstream & OutFile, ObjectType ObT)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            switch (ObT)
            {
            case ELEVATOR:
            {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            case CARD:
            {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            default:
                break;
            }
        }
    }
}


Elevator* Grid::HasElevator(const CellPosition& pos) const
{
    if (!pos.IsValidCell()) return NULL;
    return CellList[pos.VCell()][pos.HCell()]->HasElevator();
}

Card* Grid::HasCard(const CellPosition& pos) const
{
    if (!pos.IsValidCell()) return NULL;
    return CellList[pos.VCell()][pos.HCell()]->HasCard();
}

Elevator* Grid::GetNextElevator(const CellPosition & position)
{
    int startH = position.HCell();
    for (int i = position.VCell(); i >= 0; i--)
    {
        for (int j = startH; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            Elevator* pElevator = dynamic_cast<Elevator*>(pObj);
            if (pElevator) return pElevator;
        }
        startH = 0;
    }
    return NULL;
}

void Grid::UpdateInterface() const
{
    if (UI.InterfaceMode == MODE_DESIGN)
    {
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawCellOrCard(pOut);
            }
        }

        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawElevator(pOut);
            }
        }

        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->Draw(pOut);
        }
    }
    else
    {
        string playersInfo = "";
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->AppendPlayerInfo(playersInfo);
            if (i < MaxPlayerCount - 1) playersInfo += ", ";
        }
        playersInfo += " | Turn = P" + to_string(currPlayerNumber);
        pOut->PrintPlayersInfo(playersInfo);
    }
}

void Grid::PrintErrorMessage(string msg)
{
    pOut->PrintMessage(msg);
    int x, y;
    pIn->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}
