#pragma once

#include <fstream>
using namespace std;

#include "Grid.h"
#include "CellPosition.h"

// Base Class for All Stationary Grid Objects (Elevators and Cards)
class GameObject
{
protected:
    CellPosition position; // Cell position of the GameObject
    Cell* gameObjectCell; 



public:

    GameObject(const CellPosition& pos); // Constructor for initializing data members
    virtual ~GameObject();

    CellPosition GetPosition() const;     // A Getter for position

    Cell* GetCell() const;
    void SetCell(Cell* cell);

    // Polymorphic Virtual Routines
    virtual void Draw(Output* pOut) const = 0;
    virtual void Apply(Grid* pGrid, Player* pPlayer) = 0;
    
    // File I/O Serialization
    virtual void Save(ofstream & OutFile) = 0;
    virtual void Load(ifstream & InFile) = 0;
};
