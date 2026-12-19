#pragma once

#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)

	int stepCount;		   // step count which is the same as his cellNum: from 1 to NumVerticalCells*NumHorizontalCells
	int wallet;		       // player's wallet (how many coins he has -- integer)
	int justRolledDiceNum; // the current dice number which is just rolled by the player
	int turnCount;         // a counter that starts with 0, is incremented with each dice roll

	// Yehia: Support for Card 3 (ban 2 turns) and Card 4 (extra turn)
	int bannedTurns;
	bool extraTurn;

	// Yassin: Support for Cancelled turns rule, total steps tie-breaker, and Reset
	int cancelledTurns;
	int actualSteps;
	int chainDepth; // Guards against cyclic Card 5 <-> Card 6 chains

public:

	Player(Cell * pCell, int playerNum);

	// ====== Setters and Getters ======

	int GetPlayerNum() const;

	void SetCell(Cell * cell);
	Cell* GetCell() const;

	void SetWallet(int wallet);
	int GetWallet() const;

	int GetTurnCount() const;

	int GetStepCount() const;
	void SetStepCount(int steps);

	void AddBannedTurns(int turns);
	void SetBannedTurns(int turns);
	int GetBannedTurns() const;
	void DecrementBannedTurns();

	void SetExtraTurn(bool val);
	bool HasExtraTurn() const;

	int GetCancelledTurns() const;
	void IncrementCancelledTurns();
	int GetActualSteps() const;
	int GetChainDepth() const;
	void SetChainDepth(int depth);
	void Reset(Cell* startCell);

	// ====== Drawing Functions ======

	void Draw(Output* pOut) const;
	void ClearDrawing(Output* pOut) const;

	// ====== Game Functions ======

	void Move(Grid * pGrid, int diceNumber, bool paidInputDiceFee = false);
	void AppendPlayerInfo(string & playersInfo) const;
};
