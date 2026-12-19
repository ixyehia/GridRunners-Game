#include "Output.h"
#include "Input.h"

Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1210; 
	UI.height = 610; 
	UI.wx = 20;
	UI.wy = 20;

	UI.CellWidth = UI.width / NumHorizontalCells;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	// Dark Cyberpunk Theme Palette
	UI.MsgColor = GOLD;
	UI.PlayerInfoColor = LIGHTBLUE;

	UI.ToolBarColor = BLACK;
	UI.StatusBarColor = DARKGRAY; 

	UI.GridLineColor = DARKCYAN;

	UI.CellColor_NoCard = BLACK;
	UI.CellNumFont = 12;
	UI.CellNumColor = LIGHTCYAN;

	UI.CellColor_HasCard = DARKBLUE;
	UI.CardNumFont = 24;
	UI.CardNumColor = YELLOW;

	

	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight-5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = GREEN;
	UI.PlayerColors[1] = RED;
	UI.PlayerColors[2] = YELLOW;
	UI.PlayerColors[3] = MAGENTA;

	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy); 
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{ 
	return new window(w, h, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}

// Yehia
int Output::GetCellStartX(const CellPosition & cellPos) const
{
	if (!cellPos.IsValidCell())
		return 0;

	return cellPos.HCell() * UI.CellWidth;
}

// Yehia
int Output::GetCellStartY(const CellPosition & cellPos) const
{
	if (!cellPos.IsValidCell())
		return 0;

	return UI.ToolBarHeight + cellPos.VCell() * UI.CellHeight;
}

// Yehia
void Output::DrawCardNumber(const CellPosition & cellPos, int cardNum) const
{
	if (!cellPos.IsValidCell() || cardNum == -1)
		return;

	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.CardNumColor);
	pWind->SetFont(UI.CardNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cardNum);

	int x = cellStartX + (UI.CellWidth - w) / 2;
	int y = cellStartY + (UI.CellHeight - h) / 2;

	pWind->DrawInteger(x, y, cardNum);
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

// Yehia
void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];
	
	MenuItemImages[ITM_ADD_ELEVATOR] = "images\\Menu_Elevator.jpg";
	MenuItemImages[ITM_ADD_CARD] = "images\\Menu_Card.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\Menu_Copy.jpg";
	MenuItemImages[ITM_CUT_CARD] = "images\\Menu_Cut.jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\Menu_Paste.jpg";
	MenuItemImages[ITM_EDIT_CARD] = "images\\Menu_Edit.jpg";
	MenuItemImages[ITM_DELETE_GAME_OBJECT] = "images\\Menu_Delete.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\Menu_Save.jpg";
	MenuItemImages[ITM_OPEN_GRID] = "images\\Menu_Open.jpg";
	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	MenuItemImages[ITM_CANCEL] = "images\\Menu_Cancel.jpg";

	for(int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

// Yehia
void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();

	string MenuItemImages[PLAY_ITM_COUNT];
	
	MenuItemImages[ITM_ROLL_DICE] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_INPUT_DICE_VALUE] = "images\\Menu_InputDice.jpg";
	MenuItemImages[ITM_NEW_GAME] = "images\\Menu_NewGame.jpg";
	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\Menu_SwitchToGrid.jpg";
	MenuItemImages[ITM_EXIT_PLAY] = "images\\Menu_Exit.jpg";

	for(int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

void Output::PrintMessage(string msg) const	
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");   
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//Mostafa (Updated with current-player turn highlight)
void Output::PrintPlayersInfo(string info) {
	int infoStartX = PLAY_ITM_COUNT * UI.MenuItemWidth;
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(infoStartX, 0, UI.width, UI.ToolBarHeight);

	pWind->SetFont(14, BOLD, BY_NAME, "Consolas");

	// Detect current player from "... | Turn = P<num>" and highlight their info
	size_t turnPos = info.find("Turn = P");
	if (turnPos != string::npos && turnPos + 8 < info.size())
	{
		char pDigit = info[turnPos + 8];
		int pIdx = pDigit - '0';
		string tag = string("P") + pDigit + "(";
		size_t startPos = info.find(tag);
		size_t endPos = (startPos != string::npos) ? info.find(')', startPos) : string::npos;

		if (pIdx >= 0 && pIdx < MaxPlayerCount && startPos != string::npos && endPos != string::npos)
		{
			string before = info.substr(0, startPos);
			string active = info.substr(startPos, endPos - startPos + 1);
			string after = info.substr(endPos + 1);

			int w1 = 0, w2 = 0, w3 = 0, h = 0;
			if (!before.empty()) pWind->GetStringSize(w1, h, before);
			pWind->GetStringSize(w2, h, active);
			if (!after.empty()) pWind->GetStringSize(w3, h, after);

			int curX = UI.width - (w1 + w2 + w3) - 18;
			int textY = (UI.ToolBarHeight - h) / 2;

			if (!before.empty())
			{
				pWind->SetPen(UI.PlayerInfoColor);
				pWind->DrawString(curX, textY, before);
				curX += w1;
			}

			// Highlight box + active player's color around current player's stats
			color hiColor = UI.PlayerColors[pIdx];
			pWind->SetPen(hiColor, 2);
			pWind->SetBrush(DARKBLUE);
			pWind->DrawRectangle(curX - 4, textY - 4, curX + w2 + 4, textY + h + 4, FRAME);
			pWind->SetPen(hiColor);
			pWind->DrawString(curX, textY, active);
			curX += w2;

			if (!after.empty())
			{
				pWind->SetPen(GOLD);
				pWind->DrawString(curX, textY, after);
			}
			return;
		}
	}

	pWind->SetPen(UI.PlayerInfoColor);
	int w = 0, h = 0;
	pWind->GetStringSize(w, h, info);
	pWind->DrawString(UI.width - w - 15, (UI.ToolBarHeight - h) / 2, info);
}


void Output::DrawCell(const CellPosition & cellPos, int cardNum) const
{
	if (!cellPos.IsValidCell())
		return;

	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	if (cardNum == -1)
		pWind->SetBrush(UI.CellColor_NoCard);
	else
		pWind->SetBrush(UI.CellColor_HasCard);

	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int rightPadding = (cellPos.HCell() == NumHorizontalCells - 1) ? 14 : 4;
	int x = cellStartX + (UI.CellWidth - w - rightPadding);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	if (cardNum != -1)
		DrawCardNumber(cellPos, cardNum);
	
}
//Mostafa DrawPlayer as small circle
void Output::DrawPlayer(const CellPosition& cellPos, int playerNum, color playerColor) const {
	if (!cellPos.IsValidCell() || playerNum < 0 || playerNum >= MaxPlayerCount)
		return;

	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);
	int radius = 9;
	int xOffset = (playerNum % 2) * (radius * 2 + 4);
	int yOffset = (playerNum / 2) * (radius * 2 + 4);
	int centerX = cellStartX + 3 + radius + xOffset;
	int centerY = cellStartY + 3 + radius + yOffset;


	pWind->SetPen(playerColor);
	pWind->SetBrush(playerColor);
	pWind->DrawCircle(centerX, centerY, radius);
}


//Mostafa DrawElevator using an image
void Output::DrawElevator(const CellPosition& elevCell) const {
	if (!elevCell.IsValidCell())
		return;

	int cellStartX = GetCellStartX(elevCell);
	int cellStartY = GetCellStartY(elevCell);

	int x = cellStartX + (UI.CellWidth - UI.ElevatorXOffset) / 2;
	int y = cellStartY + (UI.CellHeight - UI.ElevatorYOffset) / 2;

	string elevatorImagePath = "images\\Menu_Elevator.jpg"; 
	pWind->DrawImage(elevatorImagePath, x, y, UI.ElevatorXOffset, UI.ElevatorYOffset);
}

Output::~Output()
{
	delete pWind;
}
