#include "Player.h"

#include "GameObject.h"
#include <cstdlib>

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum)
{
	this->pCell = pCell;
	this->justRolledDiceNum = 0;
	this->turnCount = 0;
	this->bannedTurns = 0;
	this->extraTurn = false;
	this->cancelledTurns = 0;
	this->actualSteps = 0;
	this->chainDepth = 0;
}

// ====== Setters and Getters ======

int Player::GetPlayerNum() const
{
	return playerNum;
}

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	if (wallet < 0)
		wallet = 0;
	this->wallet = wallet;
}

int Player::GetWallet() const
{
	return wallet;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

int Player::GetStepCount() const { return stepCount; }
void Player::SetStepCount(int steps) { stepCount = (steps < 0) ? 0 : steps; }

void Player::AddBannedTurns(int turns) { if (turns > 0) bannedTurns += turns; }
void Player::SetBannedTurns(int turns) { bannedTurns = (turns < 0) ? 0 : turns; }
int Player::GetBannedTurns() const { return bannedTurns; }
void Player::DecrementBannedTurns() { if (bannedTurns > 0) bannedTurns--; }

void Player::SetExtraTurn(bool val) { extraTurn = val; }
bool Player::HasExtraTurn() const { return extraTurn; }

int Player::GetCancelledTurns() const { return cancelledTurns; }
void Player::IncrementCancelledTurns() { cancelledTurns++; }
int Player::GetActualSteps() const { return actualSteps; }
int Player::GetChainDepth() const { return chainDepth; }
void Player::SetChainDepth(int depth) { chainDepth = (depth < 0) ? 0 : depth; }

void Player::Reset(Cell* startCell)
{
	pCell = startCell;
	stepCount = 0;
	wallet = 100;
	justRolledDiceNum = 0;
	turnCount = 0;
	bannedTurns = 0;
	extraTurn = false;
	cancelledTurns = 0;
	actualSteps = 0;
	chainDepth = 0;
}


// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	if (!pCell || !pOut)
		return;

	color playerColor = UI.PlayerColors[playerNum];
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
}

void Player::ClearDrawing(Output* pOut) const
{
	if (!pCell || !pOut)
		return;

	color cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard;
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
}

// ====== Game Functions ======

void Player::Move(Grid * pGrid, int diceNumber, bool paidInputDiceFee)
{
	if (!pGrid || !pCell || pGrid->GetEndGame())
		return;

	chainDepth = 0;

	// 0- Handle banned execution turns (e.g., Card 3)
	if (bannedTurns > 0)
	{
		DecrementBannedTurns();
		cancelledTurns++;
		turnCount++;

		pGrid->PrintErrorMessage("Player " + to_string(playerNum) + " is banned from playing this turn. Click to continue...");

		// Cancelled execution turns count normally towards the Wallet Recharging Rule
		if (turnCount == 4)
		{
			turnCount = 0;
			int roll = (diceNumber >= 1 && diceNumber <= 6) ? diceNumber : (1 + rand() % 6);
			int rechargeCoins = (cancelledTurns >= 4) ? 30 : (10 * roll);
			SetWallet(wallet + rechargeCoins);

			if (cancelledTurns >= 4)
				pGrid->PrintErrorMessage("Turn 4 (Cancelled turns >= 4): Player " + to_string(playerNum) + " received 30 coins! Click to continue...");
			else
				pGrid->PrintErrorMessage("Turn 4 (Wallet Recharge): Player " + to_string(playerNum) + " rolled " + to_string(roll) + " and received " + to_string(rechargeCoins) + " coins! Click to continue...");
		}
		return;
	}

	// 1- Increment the turnCount because calling Move() means the player took a turn
	turnCount++;

	// 2- Check turnCount for the Wallet Recharging Rule (every 4th turn)
	if (turnCount == 4)
	{
		turnCount = 0;
		int rechargeCoins = (cancelledTurns >= 4) ? 30 : (10 * diceNumber);
		SetWallet(wallet + rechargeCoins);

		if (cancelledTurns >= 4)
			pGrid->PrintErrorMessage("Turn 4 (Cancelled turns >= 4): Player " + to_string(playerNum) + " received 30 coins! Click to continue...");
		else
			pGrid->PrintErrorMessage("Turn 4 (Wallet Recharge): Player " + to_string(playerNum) + " rolled " + to_string(diceNumber) + " and received " + to_string(rechargeCoins) + " coins! Click to continue...");
		return;
	}

	// 3- Player cannot move if wallet has 0 coins (unless they just spent their coins on Input Dice fee)
	if (!paidInputDiceFee && wallet <= 0)
	{
		cancelledTurns++;
		pGrid->PrintErrorMessage("Player " + to_string(playerNum) + " has 0 coins and cannot move until wallet recharge! Click to continue...");
		return;
	}

	// 4- Set justRolledDiceNum with the passed diceNumber
	justRolledDiceNum = diceNumber;

	// 5- Get current cell position, advance by diceNumber, and update player cell
	CellPosition pos = pCell->GetCellPosition();
	int oldCellNum = pos.GetCellNum();
	pos.AddCellNum(diceNumber);
	int newCellNum = pos.GetCellNum();

	pGrid->UpdatePlayerCell(this, pos);
	stepCount = newCellNum;
	actualSteps += (newCellNum - oldCellNum);

	// 6- Check if player reached the last cell (#99)
	int lastCell = NumVerticalCells * NumHorizontalCells;
	if (newCellNum == lastCell)
	{
		pGrid->SetEndGame(true);
		return;
	}

	// 7- Apply the game object of the reached cell (if any)
	GameObject* pObj = pCell->GetGameObject();
	if (pObj != NULL)
	{
		pObj->Apply(pGrid, this);
	}

	// 8- Re-check if an applied object moved the player to cell #99
	if (pCell->GetCellPosition().GetCellNum() == lastCell)
	{
		pGrid->SetEndGame(true);
	}
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(";
	playersInfo += "W:" + to_string(wallet) + ", ";
	playersInfo += "S:" + to_string(stepCount) + ", ";
	playersInfo += "T:" + to_string(turnCount) + ")";
}