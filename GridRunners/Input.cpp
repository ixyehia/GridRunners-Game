#include "Input.h"
#include "Output.h"
#include <cctype>
#include <string>

Input::Input(window* pW) 
{
	pWind = pW;
}

void Input::GetPointClicked(int &x, int &y) const
{
	pWind->WaitMouseClick(x, y);
}

string Input::GetSrting(Output *pO) const 
{
	pWind->FlushKeyQueue();
	string Label;
	char Key;
	while(1)
	{
		keytype kt = pWind->WaitKeyPress(Key);
		if(kt == ESCAPE || (kt == ASCII && Key == 27))	// ESCAPE
		{
			pWind->FlushKeyQueue();
			return "";
		}
		if(kt != ASCII) // Ignore arrow/function keys (whose cValue can collide with ASCII 8)
			continue;
		if(Key == 13 )	// ENTER
			return Label;
		if((Key == 8) && (Label.size() >= 1))	// BackSpace
			Label.resize(Label.size() - 1);			
		else if (Key >= 32 && Key <= 126) // Printable ASCII only
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

int Input::GetInteger(Output *pO) const 
{
	int value = 0;
	TryGetInteger(pO, value);
	return value;
}

int Input::ReadIntStatus(Output* pO, int& value) const
{
	pWind->FlushKeyQueue();
	string str;
	char Key;
	while (1)
	{
		keytype kt = pWind->WaitKeyPress(Key);
		if (kt == ESCAPE || (kt == ASCII && Key == 27))
		{
			pWind->FlushKeyQueue();
			return -1;
		}
		if (kt != ASCII)
			continue;
		if (Key == 13)
			break;
		if ((Key == 8) && (str.size() >= 1))
			str.resize(str.size() - 1);
		else if (Key >= 32 && Key <= 126)
			str += Key;
		if (pO)
			pO->PrintMessage(str);
	}

	if (str.empty())
		return 0;

	size_t startIdx = (str[0] == '-' || str[0] == '+') ? 1 : 0;
	if (startIdx == str.size())
		return 0;
	for (size_t i = startIdx; i < str.size(); i++)
	{
		if (!isdigit(static_cast<unsigned char>(str[i])))
			return 0;
	}

	try {
		value = std::stoi(str);
		return 1;
	}
	catch (...) {
		return 0;
	}
}

bool Input::TryGetInteger(Output* pO, int& value) const
{
	string str = GetSrting(pO);
	if (str.empty())
		return false;

	size_t startIdx = (str[0] == '-' || str[0] == '+') ? 1 : 0;
	if (startIdx == str.size())
		return false;
	for (size_t i = startIdx; i < str.size(); i++)
	{
		if (!isdigit(static_cast<unsigned char>(str[i])))
			return false;
	}

	try {
		value = std::stoi(str);
		return true;
	}
	catch (...) {
		return false;
	}
}

ActionType Input::GetUserAction() const
{	
	int x = -1, y = -1;
	GetPointClicked(x, y); 

	if ( UI.InterfaceMode == MODE_DESIGN )	
	{
		if ( y >= 0 && y < UI.ToolBarHeight)
		{	
			int ClickedItemOrder = (x / UI.MenuItemWidth);

			switch (ClickedItemOrder)
			{
			case ITM_ADD_ELEVATOR: return ADD_ELEVATOR;
			case ITM_ADD_CARD: return ADD_CARD;
			case ITM_COPY_CARD: return COPY_CARD;
			case ITM_CUT_CARD: return CUT_CARD;
			case ITM_PASTE_CARD: return PASTE_CARD;
			case ITM_EDIT_CARD: return EDIT_CARD;
			case ITM_DELETE_GAME_OBJECT: return DELETE_OBJECT;
			case ITM_SAVE_GRID: return SAVE_GRID;
			case ITM_OPEN_GRID: return OPEN_GRID;
			case ITM_EXIT: return EXIT;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;
			case ITM_CANCEL: return EMPTY; // Cancel only acts inside active ReadActionParameters
			default: return EMPTY;
			}
		}

		if ( (y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;	
		}

		return STATUS;
	}
	else	
	{
		if ( y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItemOrder = (x / UI.MenuItemWidth);

			switch (ClickedItemOrder)
			{
			case ITM_ROLL_DICE: return ROLL_DICE;
			case ITM_INPUT_DICE_VALUE: return INPUT_DICE_VALUE;
			case ITM_NEW_GAME: return NEW_GAME;
			case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
			case ITM_EXIT_PLAY: return EXIT;
			default: return EMPTY;
			}
		}

		if ( (y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;	
		}

		return STATUS;
	}	
}

CellPosition Input::GetCellClicked() const
{
	int x, y;
	GetPointClicked(x, y);
	return GetCellFromPixels(x, y);
}

CellPosition Input::GetCellFromPixels(int x, int y) const
{
	CellPosition cellPos(-1, -1);

	if (y >= UI.ToolBarHeight && y < (UI.height - UI.StatusBarHeight) && x >= 0 && x < UI.width)
	{
		int vCell = (y - UI.ToolBarHeight) / UI.CellHeight;
		int hCell = x / UI.CellWidth;

		if (vCell >= 0 && vCell < NumVerticalCells && hCell >= 0 && hCell < NumHorizontalCells)
		{
			cellPos.SetVCell(vCell);
			cellPos.SetHCell(hCell);
		}
	}

	return cellPos;
}

char Input::GetYesNo(Output* pO, const string& prompt) const
{
	if (pO)
		pO->PrintMessage(prompt);

	pWind->FlushKeyQueue();
	char key = 0;
	while (true)
	{
		keytype kt = pWind->WaitKeyPress(key);
		if (kt == ASCII)
		{
			if (key == 'y' || key == 'Y')
			{
				if (pO) pO->ClearStatusBar();
				return 'y';
			}
			if (key == 'n' || key == 'N')
			{
				if (pO) pO->ClearStatusBar();
				return 'n';
			}
		}
	}
}

bool Input::IsCancel(int x, int y) const
{
	if (UI.InterfaceMode == MODE_DESIGN && y >= 0 && y < UI.ToolBarHeight)
	{
		int ClickedItemOrder = (x / UI.MenuItemWidth);
		return (ClickedItemOrder == ITM_CANCEL);
	}
	return false;
}
