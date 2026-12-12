#include "World/Building.h"

Building::Building(const std::string& name, BuildingType type, Rectangle footprint, WallSide doorSide, const std::string& ownerName)
    : name(name)
    , type(type)
    , footprint(footprint)
    , doorSide(doorSide)
    , ownerName(ownerName)
{
}

// ---------------- What the building is ----------------

const std::string& Building::GetName() const
{
    return name;
}

BuildingType Building::GetType() const
{
    return type;
}

Rectangle Building::GetFootprint() const
{
    return footprint;
}

// ---------------- Owner ----------------

const std::string& Building::GetOwnerName() const
{
    return ownerName;
}

void Building::SetOwnerName(const std::string& newOwnerName)
{
    ownerName = newOwnerName;
}

bool Building::HasOwner() const
{
    // An empty name means nobody owns the building.
    return !ownerName.empty();
}

// ---------------- Door ----------------

WallSide Building::GetDoorSide() const
{
    return doorSide;
}

Vector2 Building::GetDoorPosition() const
{
    // The four edges of the footprint, named so the switch below reads like a sentence.
    const float leftEdge = footprint.x;
    const float rightEdge = footprint.x + footprint.width;
    const float topEdge = footprint.y;
    const float bottomEdge = footprint.y + footprint.height;

    // The middle of the footprint, so the door sits in the middle of its wall.
    const float middleX = footprint.x + footprint.width / 2.0f;
    const float middleY = footprint.y + footprint.height / 2.0f;

    switch (doorSide)
    {
    case WallSide::Top:    return { middleX, topEdge };      // middle of the top wall
    case WallSide::Bottom: return { middleX, bottomEdge };   // middle of the bottom wall
    case WallSide::Left:   return { leftEdge, middleY };     // middle of the left wall
    case WallSide::Right:  return { rightEdge, middleY };    // middle of the right wall
    }

    // Never reached but it wont compile without it
    return { middleX, middleY };
}

Vector2 Building::GetEntrancePosition() const
{
    // the door and add the entrance distance in the direction outside the building
    Vector2 entrancePosition = GetDoorPosition();

    switch (doorSide)
    {
    case WallSide::Top:    entrancePosition.y -= entranceDistance; break;   // outside is above the top wall
    case WallSide::Bottom: entrancePosition.y += entranceDistance; break;   // outside is below the bottom wall
    case WallSide::Left:   entrancePosition.x -= entranceDistance; break;   // outside is left of the left wall
    case WallSide::Right:  entrancePosition.x += entranceDistance; break;   // outside is right of the right wall
    }

    return entrancePosition;
}
