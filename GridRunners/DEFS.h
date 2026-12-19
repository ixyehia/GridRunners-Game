#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 2
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode
	ADD_ELEVATOR,	// Add Elevator Action
	ADD_CARD,		// Add Program Card Action
	COPY_CARD,		// Copy Card to clipboard
	CUT_CARD,		// Cut Card to clipboard
	PASTE_CARD,		// Paste Card from clipboard
	EDIT_CARD,		// Edit Card parameters
	DELETE_OBJECT,	// Delete Game Object
	SAVE_GRID,		// Save Grid to file
	OPEN_GRID,		// Open Grid from file
	EXIT,			// Exit Application
	TO_PLAY_MODE,	// Switch to Mainframe Play Mode

	// [2] Actions of Play Mode
	ROLL_DICE,		// Roll Execution Dice
	INPUT_DICE_VALUE,// Input Dice Value manually
	NEW_GAME,		// Restart game
	TO_DESIGN_MODE,	// Switch back to Design Mode

	// [3] Navigation / Click Areas
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS 			// Status Bar Click Area
};

enum ObjectType // Used for SaveAll in Grid
{
	ELEVATOR,
	CARD
};

#endif

