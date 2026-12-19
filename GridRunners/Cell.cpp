#include "Cell.h"

#include "Grid.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"

Cell::Cell(const CellPosition & pos) : position(pos)
{
	// Initializes data members (position & pGameObject)
	pGameObject = NULL;
}

Cell::Cell(int v, int h) : position(v, h)
{
	// Initializes data members (position & pGameObject)
	pGameObject = NULL;
}


// ======= Setters and Getters Functions ======= 


CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetGameObject(GameObject * pGObj)
{
	if (pGObj != NULL && pGameObject != NULL) // Cell already contains an object
		return false;        // Do NOT add and return false

	pGameObject = pGObj;
	return true;
}

GameObject * Cell::GetGameObject() const
{
	return pGameObject;
}

Elevator * Cell::HasElevator() const
{
	return dynamic_cast<Elevator*>(pGameObject);
}

Card * Cell::HasCard() const
{
	return dynamic_cast<Card *>(pGameObject);
}


// ======= Drawing Functions ======= 

void Cell::DrawCellOrCard(Output* pOut) const
{
	// Checks if there is a Card on the cell
	if (HasCard())
		pGameObject->Draw(pOut); // Draw card
	else
		pOut->DrawCell(position, -1); // Draw empty cell
}

// Separated from above function because Elevators should be drawn AFTER all cells are drawn
void Cell::DrawElevator(Output* pOut) const
{
	if (HasElevator())
		pGameObject->Draw(pOut); // Draw elevator
}
