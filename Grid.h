#pragma once

#include <fstream>
using namespace std;

#include "UI_Info.h"
#include "DEFS.h"
#include "Input.h"
#include "Output.h"
#include "CellPosition.h"

class Cell;
class GameObject;
class Elevator;
class Card;
class Player;

class Grid
{
    Output* pOut;
    Input* pIn;

    Cell* CellList[NumVerticalCells][NumHorizontalCells];
    Player* PlayerList[MaxPlayerCount];
    int currPlayerNumber;

    Card* Clipboard;
    bool isCutClipboard; // Tracks whether Clipboard holds an un-pasted Cut card
    bool endGame;
    bool finalRoundTriggered; // Yassin: Tracks whether any player reached Cell 99 so all 4 players finish the round

public:
    Grid(Input * pIn, Output * pOut);

    // Adding/Removing GameObjects
    Cell* AddObjectToCell(GameObject * pNewObject);
    void RemoveObjectFromCell(const CellPosition & pos);
    void UpdatePlayerCell(Player * player, const CellPosition & newPosition);

    // Setters & Getters
    Input* GetInput() const;
    Output* GetOutput() const;

    void SetClipboard(Card * card, bool isCut = false);
    Card* GetClipboard() const;
    bool HasCutClipboard() const;
    void RestoreCutCard();
    void ConsumeClipboard();
    void ClearClipboard();

    void SetEndGame(bool endGame);
    bool GetEndGame() const;
    bool IsFinalRound() const;

    void AdvanceCurrentPlayer();
    Player* GetCurrentPlayer() const;
    Player* GetNextPlayer() const; // Yehia: For Card 7
    int CollectPercentageFromOthers(Player* pReceiver, int percent); // Yehia: For Card 9

    // Yassin: New Game, Delete GameObject, and Winner Determination helpers
    void ResetPlayers();
    Player* GetWinner() const;
    void PrintWinnerMessage(bool alreadyOver = false);
    GameObject* GetGameObject(const CellPosition& pos) const;
    void DetachElevatorFromGroups(const CellPosition& pos);


    // Search Operations
    Elevator* HasElevator(const CellPosition& pos) const;	// Checks if CellPosition has an Elevator. Returns pointer if Elevator, or NULL if not
    Card* HasCard(const CellPosition& pos) const;           // Checks if CellPosition has a Card. Returns pointer if Card, or NULL if not
    Elevator* GetNextElevator(const CellPosition& position); // Gets a Pointer to the first elevator after the passed "position"

    // File Persistence Delegation (No encapsulation breach)
    int GetElevatorsCount() const;
    int GetCardsCount() const;
    void ClearGrid();
    void ResolveLoadedElevators();
    void SaveAll(ofstream & OutFile, ObjectType ObT) ;

    // ========= User Interface Functions =========

    void UpdateInterface() const;		// It Updates the Grid according to the last state of the game
                                        // In Design mode, it draws all cells/cards THEN all Elevators THEN all players
                                        // In Play mode, it only draws the player's info on the right side of the toolbar
                                        // Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
                                        //       and the cards/Elevators positions do NOT change already in Play Mode

    void PrintErrorMessage(string msg); // Prints an error message on statusbar, Waits for mouse click then clears statusbar
                                        // We added this function once here because it is used many times by other classes
    ~Grid(); // A destructor for any needed deallcations
};
