#pragma once 

#include "UI_Info.h"
#include "CellPosition.h"

// Class forward declarations (their #include is in the .cpp file)
class Grid;
class Output;
class GameObject;
class Elevator;
class Card;
class Player;

class Cell
{
	const CellPosition position;	// the cell position (vCell and hCell) --> will not change after the Cell is constructed

	GameObject * pGameObject;       // a pointer to the GameObject existing in the Cell (if any)
	                                // if no GameObject in this Cell, pGameObject should be NULL

public:

	Cell(const CellPosition & pos); // A constructor initializes the cell position with the passed CellPosition
	Cell(int v, int h);		        // A constructor initializes the cell position with the passed vCell and hCell

	// ======= Setters and Getters Functions ======= 

	CellPosition GetCellPosition() const;   // A getter for the "position" data member
	
	bool SetGameObject(GameObject * pGObj);	// A setter for pGameObject of the cell
	                                        // It does NOT add the object and returns false if the cell already contains one
	GameObject * GetGameObject() const;     // A getter for pGameObject of the cell
		
	Elevator * HasElevator() const;	// Checks if pGameObject is an Elevator. Returns pointer if Elevator, or NULL if not
	Card * HasCard() const;	        // Checks if pGameObject is a Card. Returns pointer if Card, or NULL if not
	
	// ======= Drawing Functions ======= 

	void DrawCellOrCard(Output* pOut) const;	// Draws the Cell either with Card or empty (no cards/elevators overlap)
	void DrawElevator(Output* pOut) const;	    // Draws the Elevator of the Cell if found
	                                            // The two Draw functions are separated because all cells are drawn first,
	                                            // then all elevators, in order to avoid overlapping.
};
