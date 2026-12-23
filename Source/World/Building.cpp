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

Vector2 Building::GetRandomPositionInside() const
{
    // how far from walls limit
    const float distanceFromWalls = wallThickness + 10.0f;

    // The smaller rectangle where the point can be: the footprint with that distance removed on every side.
    const int leftLimit = static_cast<int>(footprint.x + distanceFromWalls);
    const int rightLimit = static_cast<int>(footprint.x + footprint.width - distanceFromWalls);
    const int topLimit = static_cast<int>(footprint.y + distanceFromWalls);
    const int bottomLimit = static_cast<int>(footprint.y + footprint.height - distanceFromWalls);

    // GetRandomValue (raylib) 
    return { static_cast<float>(GetRandomValue(leftLimit, rightLimit)), static_cast<float>(GetRandomValue(topLimit, bottomLimit)) };
}

// ---------------- Assembly line (factories only) ----------------

void Building::AddAssemblyLine(Rectangle machine, Vector2 workLocation)
{
    assemblyLines.push_back({ machine, workLocation });
}

Vector2 Building::GetRandomAssemblyLineLocation() const
{
    // Failsafe: a factory without assembly lines still gives a valid place to stand.
    if (assemblyLines.empty())
    {
        return GetRandomPositionInside();
    }

    const int lastIndex = static_cast<int>(assemblyLines.size()) - 1;
    const int pickedIndex = GetRandomValue(0, lastIndex);
    return assemblyLines[pickedIndex].workLocation;
}

// ---------------- Bakery (bakeries only) ----------------

void Building::SetBakeryLocations(Vector2 newOvenLocation, Vector2 newFrontDeskLocation)
{
    ovenLocation = newOvenLocation;
    frontDeskLocation = newFrontDeskLocation;
}

Vector2 Building::GetOvenLocation() const
{
    return ovenLocation;
}

Vector2 Building::GetFrontDeskLocation() const
{
    return frontDeskLocation;
}

void Building::SetOpen(bool newIsOpen)
{
    isOpen = newIsOpen;
}

bool Building::IsOpen() const
{
    return isOpen;
}

// ---------------- Drawing ----------------

/// <summary>
/// The wall colour of each type of building
/// </summary>
static Color GetWallColor(BuildingType type)
{
    switch (type)
    {
    case BuildingType::Factory: return DARKGRAY;   // grey concrete
    case BuildingType::House:   return BROWN;      // wooden house
    case BuildingType::Restaurant: return MAROON;  // red brick
	case BuildingType::Bakery: return ORANGE;      // orange brick
    }

    // Never reached, same reason as in GetDoorPosition.
    return BLACK;
}

void Building::Draw() const
{
    const Color wallColor = GetWallColor(type);

    // The floor - colourde with a fade of the walls
    const float floorTransparency = 0.15f;   // 0 is invisible, 1 is the full wall colour
    DrawRectangleRec(footprint, Fade(wallColor, floorTransparency));

    // The assembly lines, on top of the floor. The list is empty for every building that is not a factory.
    for (const AssemblyLine& assemblyLine : assemblyLines)
    {
        DrawRectangleRec(assemblyLine.machine, LIGHTGRAY);
        DrawRectangleLinesEx(assemblyLine.machine, 2.0f, GRAY);   // a 2 pixel outline, so it stands out from the floor
    }

    // The four walls. DrawWall leaves the gap for the door in the door wall.
    DrawWall(WallSide::Top, wallColor);
    DrawWall(WallSide::Bottom, wallColor);
    DrawWall(WallSide::Left, wallColor);
    DrawWall(WallSide::Right, wallColor);

    // The name
    const int fontSize = 20;
    const int gapAboveBuilding = 4;   // pixels between the bottom of the text and the top wall
    const int nameWidth = MeasureText(name.c_str(), fontSize);
    const int nameLeft = static_cast<int>(footprint.x + footprint.width / 2.0f) - nameWidth / 2;
    const int nameTop = static_cast<int>(footprint.y) - fontSize - gapAboveBuilding;
    DrawText(name.c_str(), nameLeft, nameTop, fontSize, wallColor);

    // The owner's name, written in the middle of the floor. Only for buildings that have an owner.
    if (HasOwner())
    {
        const int ownerFontSize = 16;
        const int ownerNameWidth = MeasureText(ownerName.c_str(), ownerFontSize);
        const int ownerNameLeft = static_cast<int>(footprint.x + footprint.width / 2.0f) - ownerNameWidth / 2;
        const int ownerNameTop = static_cast<int>(footprint.y + footprint.height / 2.0f) - ownerFontSize / 2;
        DrawText(ownerName.c_str(), ownerNameLeft, ownerNameTop, ownerFontSize, wallColor);
    }

    // The sign of the bakery, on its right side.
    if (type == BuildingType::Bakery)
    {
        DrawText(isOpen ? "Open" : "Closed", static_cast<int>(footprint.x + footprint.width) + 8, static_cast<int>(footprint.y), 16, wallColor);
    }
}

void Building::DrawWall(WallSide side, Color wallColor) const
{
    // First the whole wall as one rectangle, lying inside the footprint along the chosen edge.
    Rectangle wall = { 0.0f, 0.0f, 0.0f, 0.0f };

	// then the rectangle is moved to the right place depending on which wall it is.
    switch (side)
    {
    case WallSide::Top:
        wall = { footprint.x, footprint.y, footprint.width, wallThickness };
        break;
    case WallSide::Bottom:
        wall = { footprint.x, footprint.y + footprint.height - wallThickness, footprint.width, wallThickness };
        break;
    case WallSide::Left:
        wall = { footprint.x, footprint.y, wallThickness, footprint.height };
        break;
    case WallSide::Right:
        wall = { footprint.x + footprint.width - wallThickness, footprint.y, wallThickness, footprint.height };
        break;
    }

    // A solid wall is drawn in one piece.
    if (side != doorSide)
    {
        DrawRectangleRec(wall, wallColor);
        return;
    }

    // The door wall is drawn in two pieces, one on each side of the door.
    // The door is doorWidth pixels wide and centred on GetDoorPosition().
    const Vector2 doorPosition = GetDoorPosition();
    const float halfDoorWidth = doorWidth / 2.0f;

    // Top and bottom walls run left to right, so the door gap is cut along x.
    const bool wallRunsLeftToRight = (side == WallSide::Top || side == WallSide::Bottom);

    if (wallRunsLeftToRight)
    {
        const float doorLeftEdge = doorPosition.x - halfDoorWidth;
        const float doorRightEdge = doorPosition.x + halfDoorWidth;
        const float wallRightEnd = wall.x + wall.width;

        // Piece on the left of the door: from the left end of the wall to the door.
        DrawRectangleRec({ wall.x, wall.y, doorLeftEdge - wall.x, wall.height }, wallColor);

        // Piece on the right of the door: from the door to the right end of the wall.
        DrawRectangleRec({ doorRightEdge, wall.y, wallRightEnd - doorRightEdge, wall.height }, wallColor);
    }
    else
    {
        // Left and right walls run top to bottom, so the door gap is cut along y.
        const float doorTopEdge = doorPosition.y - halfDoorWidth;
        const float doorBottomEdge = doorPosition.y + halfDoorWidth;
        const float wallBottomEnd = wall.y + wall.height;

        // Piece above the door: from the top end of the wall to the door.
        DrawRectangleRec({ wall.x, wall.y, wall.width, doorTopEdge - wall.y }, wallColor);

        // Piece below the door: from the door to the bottom end of the wall.
        DrawRectangleRec({ wall.x, doorBottomEdge, wall.width, wallBottomEnd - doorBottomEdge }, wallColor);
    }
}
