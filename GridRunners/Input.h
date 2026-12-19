#ifndef INPUT_H
#define INPUT_H

#include "DEFS.h"
#include "UI_Info.h" 
#include "CMUgraphicsLib\CMUgraphics.h"
#include "CellPosition.h"

class Output;  

class Input
{
private:
	window *pWind;

public:
	Input(window *pW);

	void GetPointClicked(int &x, int &y) const;
	string GetSrting(Output* pO) const;
	int GetInteger(Output* pO) const;
	bool TryGetInteger(Output* pO, int& value) const;
	int ReadIntStatus(Output* pO, int& value) const; // 1=valid, 0=invalid, -1=ESC
	
	ActionType GetUserAction() const;
	CellPosition GetCellClicked() const;
	CellPosition GetCellFromPixels(int x, int y) const;
	char GetYesNo(Output* pO, const string& prompt) const;
	//new complete the function according to your cancel icon place
	bool IsCancel(int x, int y) const;
};

#endif
