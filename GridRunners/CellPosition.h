#pragma once

// CellPosition class handles grid indexing (vCell, hCell) and cell numbers (1 to 99)
// for the 9x11 GridRunners Mainframe Grid.
class CellPosition
{
	int vCell; // Vertical cell index: 0 to NumVerticalCells - 1 (0 at top, 8 at bottom)
	int hCell; // Horizontal cell index: 0 to NumHorizontalCells - 1 (0 at left, 10 at right)

public:
	CellPosition (); // Initializes cell to (-1, -1) [invalid/uninitialized]
	CellPosition (int v, int h); // Sets vCell and hCell if valid
	CellPosition (int cellNum);  // Sets vCell and hCell from cellNum (1 to 99)
	//Mainframe Grid layout(9 vertical x 11 horizontal) :
		// vCell=0: Nodes C89 .. C99
		// vCell=8: Nodes C1  .. C11

	CellPosition(const CellPosition& other);

	bool SetVCell(int v); // Sets vCell with validation [0 to 8]
	bool SetHCell(int h); // Sets hCell with validation [0 to 10]

	int VCell() const; // Getter for vCell
	int HCell() const; // Getter for hCell

	bool IsValidCell() const; // Validates current position

	int GetCellNum() const;   // Returns cell number (1 to 99)

	static int GetCellNumFromPosition(const CellPosition & cellPosition);  // Static conversion
	static CellPosition GetCellPositionFromNum(int cellNum);               // Static conversion

	void AddCellNum (int addedNum); // Advances position by addedNum steps
};
