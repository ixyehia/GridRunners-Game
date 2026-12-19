#include "CellPosition.h"

#define NumVerticalCells 9
#define NumHorizontalCells 11

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition (int v, int h)
{ 
	vCell = -1; 
	hCell = -1; 

	SetVCell(v);
	SetHCell(h);
}

CellPosition::CellPosition(const CellPosition& other)
{
	vCell = -1;
	hCell = -1;
	SetHCell(other.hCell);
	SetVCell(other.vCell);
}

CellPosition::CellPosition (int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

// Yassin
bool CellPosition::SetVCell(int v)
{
	if (v >= 0 && v < NumVerticalCells)
	{
		vCell = v;
		return true;
	}
	return false;
}

// Yassin
bool CellPosition::SetHCell(int h) 
{
	if (h >= 0 && h < NumHorizontalCells)
	{
		hCell = h;
		return true;
	}
	return false;
}
int CellPosition::VCell() const 
{
	return vCell;
}

int CellPosition::HCell() const 
{
	return hCell;
}

// Yassin
bool CellPosition::IsValidCell() const
{
	return (vCell >= 0 && vCell < NumVerticalCells && hCell >= 0 && hCell < NumHorizontalCells);
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

// Yassin
int CellPosition::GetCellNumFromPosition(const CellPosition & cellPosition)
{
	if (!cellPosition.IsValidCell())
		return -1;

	int v = cellPosition.VCell();
	int h = cellPosition.HCell();

	return (NumVerticalCells - 1 - v) * NumHorizontalCells + h + 1;
}

// Yassin
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	CellPosition cellPos; 

	int maxCells = NumVerticalCells * NumHorizontalCells; 
	if (cellNum >= 1 && cellNum <= maxCells)
	{
		int v = (NumVerticalCells - 1) - ((cellNum - 1) / NumHorizontalCells);
		int h = (cellNum - 1) % NumHorizontalCells;

		cellPos.SetVCell(v);
		cellPos.SetHCell(h);
	}

	return cellPos;
}

// Yassin
void CellPosition::AddCellNum (int addedNum)
{
	if (!IsValidCell())
		return;

	int newCellNum = GetCellNum() + addedNum;
	int maxCells = NumVerticalCells * NumHorizontalCells;

	if (newCellNum > maxCells)
		newCellNum = maxCells;
	else if (newCellNum < 1)
		newCellNum = 1;

	(*this) = GetCellPositionFromNum(newCellNum);
}
