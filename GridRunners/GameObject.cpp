#include "GameObject.h"

GameObject::GameObject(const CellPosition& pos)
{
    position = pos;
    gameObjectCell = NULL;
}

Cell* GameObject::GetCell() const
{
    return gameObjectCell;
}

void GameObject::SetCell(Cell* cell)
{
    gameObjectCell = cell;
}

CellPosition GameObject::GetPosition() const
{
    return position;
}

GameObject::~GameObject()
{
}
