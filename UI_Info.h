#ifndef UI_INFO_H
#define UI_INFO_H

#include "CMUgraphicsLib\CMUgraphics.h"

#define NumHorizontalCells 11
#define NumVerticalCells 9
#define MaxPlayerCount 4

enum GUI_MODE		// Graphical user interface mode
{
	MODE_DESIGN,	// Design mode (startup mode)
	MODE_PLAY       // Play mode
};

enum DESIGN_MODE_ITEMS // Items of Design Mode
{
	ITM_ADD_ELEVATOR,        // Add Elevator
	ITM_ADD_CARD,            // Add Program Card
	ITM_COPY_CARD,           // Copy Card
	ITM_CUT_CARD,            // Cut Card
	ITM_PASTE_CARD,          // Paste Card
	ITM_EDIT_CARD,           // Edit Card
	ITM_DELETE_GAME_OBJECT,  // Delete Game Object
	ITM_SAVE_GRID,           // Save Grid
	ITM_OPEN_GRID,           // Open Grid
	ITM_EXIT,                // Exit Application
	ITM_SWITCH_TO_PLAY_MODE, // Switch to Play Mode
	ITM_CANCEL,              // Cancel ongoing action (Added for Phase 2)

	DESIGN_ITM_COUNT         // Number of items in Design Mode
};

enum PLAY_MODE_ITEMS // Items of Play Mode
{
	ITM_ROLL_DICE,             // Roll Execution Dice
	ITM_INPUT_DICE_VALUE,      // Input Dice Value
	ITM_NEW_GAME,              // New Game
	ITM_SWITCH_TO_DESIGN_MODE, // Switch to Design Mode
	ITM_EXIT_PLAY,             // Exit Application (Play Mode)

	PLAY_ITM_COUNT             // Number of items in Play Mode
};

__declspec(selectany) // Prevent redefinition error

struct UI_Info	// User Interface Info
{
	GUI_MODE InterfaceMode;

	int	width, height,			// Window width and height
		wx , wy,				// Window starting coordinates
		StatusBarHeight,		// Status Bar Height
		ToolBarHeight,			// Tool Bar Height
		MenuItemWidth;			// Width of each item in toolbar menu
	
	int CellHeight;				// Height of 1 CELL
	int CellWidth;				// Width of 1 CELL
	
	color MsgColor;				// Messages color (statusbar)
	color PlayerInfoColor;		// Players' Info color (toolbar right)

	color CellColor_HasCard;	// Cell color if it has a program card
	color CellColor_NoCard;		// Cell color if empty

	color ToolBarColor;			// Toolbar background color
	color StatusBarColor;		// Statusbar background color

	color GridLineColor;		// Color of mainframe grid lines

	int CellNumFont;			// Font size of cell numbers
	color CellNumColor;			// Cell number color

	int CardNumFont;			// Font size of program card numbers
	color CardNumColor;			// Program card number color

	int ElevatorXOffset;		// Horizontal space offset for elevator
	int ElevatorYOffset;		// Vertical space offset for elevator

	color PlayerColors[MaxPlayerCount];	// colors for GridRunners 1 to 4

} UI ;

#endif
