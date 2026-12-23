// Building.h : one building of the town described by data only.

#pragma once

#include <string>     // std::string, for the name and the owner
#include "raylib.h"   // Rectangle and Vector2
#include <vector>     // 

/// <summary>
///How the AI identifies what the buiding is for
/// </summary>
enum class BuildingType
{
    House,     
    Factory,   
    Restaurant,
    Bakery
};

/// <summary>
/// One of the four walls of a building, seen from above on the screen.
/// Used to say which wall has the door in it.
/// </summary>
enum class WallSide
{
    Top,       // the wall at the top of the screen (smallest y)
    Bottom,    // the wall at the bottom of the screen (biggest y)
    Left,      // the wall on the left of the screen (smallest x)
    Right      // the wall on the right of the screen (biggest x)
};

// ---------------- Factory only ----------------
struct AssemblyLine
{
    Rectangle machine;      // the grey rectangle drawn on the floor, in pixels
    Vector2 workLocation;   // where the worker stands, next to the machine and not on top of it
};

// ---------------- Bakery only ----------------



class Building
{
public:
    /// <summary>
    /// Creates a building. It never moves or changes shape after this.
    /// </summary>
    /// <param name="name">Unique name, also used to find the building, for example "Factory" or "House_1".</param>
    /// <param name="type">House or Factory.</param>
    /// <param name="footprint">The rectangle the building covers on the ground, in pixels from the top left corner of the window.</param>
    /// <param name="doorSide">Which of the four walls has the door. The three other walls are solid.</param>
    /// <param name="ownerName">Name of the character who owns it. Empty (the default) means nobody owns it, like the factory.</param>
    Building(const std::string& name, BuildingType type, Rectangle footprint, WallSide doorSide, const std::string& ownerName = "");

    // ---------------- What the building is ----------------

    /// <summary>
    /// The unique name of the building
    /// </summary>
    const std::string& GetName() const;

    /// <summary>
    /// House or Factory.
    /// </summary>
    BuildingType GetType() const;

    /// <summary>
    /// The rectangle the building covers, in pixels: x and y are its top left corner.
    /// </summary>
    Rectangle GetFootprint() const;

    // ---------------- Owner ----------------

    /// <summary>
    /// The name of the character who owns this building, or an empty text if nobody owns it.
    /// </summary>
    const std::string& GetOwnerName() const;

    /// <summary>
    /// Gives the building to a character, for example when the World gives each character a house (step 5).
    /// Pass an empty text to take the building away from its owner.
    /// </summary>
    /// <param name="newOwnerName">The name of the new owner, exactly as the character is named.</param>
    void SetOwnerName(const std::string& newOwnerName);

    /// <summary>
    /// True when a character owns this building.
    /// </summary>
    bool HasOwner() const;

    // ---------------- Door ----------------

    /// <summary>
    /// Which wall the door is in.
    /// </summary>
    WallSide GetDoorSide() const;

    /// <summary>
    /// The middle of the door, exactly on the wall.
    /// Usef later for pathfinding
    /// </summary>
    Vector2 GetDoorPosition() const;

    /// <summary>
    /// This is actually the point where a character should go to enter the building. It is in front of the door, not on the wall.
    /// </summary>
    Vector2 GetEntrancePosition() const;

    // Width of the gap in the door wall, in pixels. 
    static constexpr float doorWidth = 24.0f;

    // How far in front of the door the entrance point is, in pixels.
    // 35 leaves room for the name drawn above a character standing there, so it does not cover the wall.
    static constexpr float entranceDistance = 35.0f;

    /// <summary>
    /// A random point inside the building, kept away from the walls
    /// </summary>
    Vector2 GetRandomPositionInside() const;

    // ---------------- Assembly line (factories only) ----------------

    /// <summary>
    /// Picks one of the assembly lines at random, and gives the place where its worker stands.
    /// </summary>
    Vector2 GetRandomAssemblyLineLocation() const;

    /// <summary>
    /// Adds one assembly line. The World calls it for each line, right after it builds the factory.
    /// </summary>
    /// <param name="machine">The rectangle to draw, in pixels.</param>
    /// <param name="workLocation">Where the worker of this line stands, in pixels.</param>
    void AddAssemblyLine(Rectangle machine, Vector2 workLocation);

    // ---------------- Bakery (bakeries only) ----------------

    /// <summary>
    /// Places the oven and the front desk. The World calls it once, right after it builds the bakery.
    /// </summary>
    void SetBakeryLocations(Vector2 newOvenLocation, Vector2 newFrontDeskLocation);

    Vector2 GetOvenLocation() const;
    Vector2 GetFrontDeskLocation() const;

    /// <summary>
    /// The baker opens and closes the bakery.
    /// </summary>
    void SetOpen(bool newIsOpen);
    bool IsOpen() const;

    // ---------------- Drawing ----------------

    /// <summary>
    /// Draws the building seen from above: a light floor, three solid walls, the door wall with
    /// a gap of doorWidth pixels in its middle
    /// The World calls it once per frame from World::Draw.
    /// </summary>
    void Draw() const;

    // How thick the walls are, in pixels. The walls are drawn inside the footprint, so the
    // outside edge of every wall is exactly the edge of the footprint.
    static constexpr float wallThickness = 4.0f;

private:
    /// <summary>
    /// Draws one wall. A solid wall is one rectangle. The door wall is two rectangles,
    /// one on each side of the door, so the gap between them is the door.
    /// </summary>
    /// <param name="side">Which of the four walls to draw.</param>
    /// <param name="wallColor">Colour of the wall.</param>
    void DrawWall(WallSide side, Color wallColor) const;

    // Unique name, Never changes.
    std::string name;

    //  Never changes.
    BuildingType type;

    // The ground the building covers, in pixels. Never changes.
    Rectangle footprint;

    // The wall that has the door. Never changes.
    WallSide doorSide;

    // The name of the character who owns it. Empty means nobody owns it.
    std::string ownerName;

    // The assembly lines. Only factories have some, for every other building the list stays empty.
    std::vector<AssemblyLine> assemblyLines;

    // Only used by a bakery.
    Vector2 ovenLocation = { 0.0f, 0.0f };        // at the back
    Vector2 frontDeskLocation = { 0.0f, 0.0f };   // just behind the door
    bool isOpen = false;

};
