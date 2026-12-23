// World.cpp : what the World does every frame (see World.h for the overview).

#include "World/World.h"
#include "Controllers/AIController.h"   // to run every character's controller
#include <algorithm>                    // std::min

World::World()
{
    // ---- Buildings ----
    CreateBuildings();

    // ---- Characters ----
    CreateCharacters();

    
}

void World::CreateBuildings()
{
    // Empty space kept between the buildings and the edges of the window, in pixels.
    const float leftMargin = 40.0f;
    const float rightMargin = 40.0f;
    const float bottomMargin = 60.0f;

    // ---- Factory: top left corner, door facing down towards the town ----
    buildings.emplace_back("Factory", BuildingType::Factory, Rectangle{ leftMargin, 60.0f, 280.0f, 180.0f }, WallSide::Bottom);
	Building& factory = buildings.back();   // the building just added is the last one in the list
    // Its four assembly lines: two rows, with one machine on each side of an aisle that starts at the door.
    const float aisleCentre = factory.GetDoorPosition().x;
    const float machineWidth = 85.0f;
    const float machineHeight = 30.0f;
    const float machineDistanceFromAisle = 35.0f;   // from the centre of the aisle to the machine
    const float workerDistanceFromAisle = 15.0f;    // from the centre of the aisle to the worker
    const float firstRowTop = factory.GetFootprint().y + 35.0f;
    const float spaceBetweenRows = 70.0f;           // from the top of one row to the top of the next

    for (int row = 0; row < 2; ++row)
    {
        const float machineTop = firstRowTop + row * spaceBetweenRows;
        const float workerHeight = machineTop + machineHeight / 2.0f;   // level with the middle of the machine

        // The machine on the left of the aisle, then the one on the right.
        factory.AddAssemblyLine({ aisleCentre - machineDistanceFromAisle - machineWidth, machineTop, machineWidth, machineHeight }, { aisleCentre - workerDistanceFromAisle, workerHeight });
        factory.AddAssemblyLine({ aisleCentre + machineDistanceFromAisle, machineTop, machineWidth, machineHeight }, { aisleCentre + workerDistanceFromAisle, workerHeight });
    }

    // Remembered for the bakery. Do not use "factory" after the next emplace_back... the list can move in memory.
    const float factoryRightEdge = factory.GetFootprint().x + factory.GetFootprint().width;

    // ---- Restaurant: bottom left corner, door facing Right ----
    const float restaurantWidth = 240.0f;
    const float restaurantHeight = 180.0f;
    const float restaurantTop = GetScreenHeight() - bottomMargin - restaurantHeight;
    buildings.emplace_back("Restaurant", BuildingType::Restaurant, Rectangle{ leftMargin, restaurantTop, restaurantWidth, restaurantHeight }, WallSide::Right);

    // ---- Houses: two neighbourhoods of four houses on the right side ----
    const float houseWidth = 90.0f;
    const float houseHeight = 80.0f;
    const float spaceBetweenHouses = 30.0f;   // wide enough so the names "House_1", "House_2"... do not touch
    const int housesPerRow = 4;

    // The whole row is pushed against the right margin, so it starts this far from the left edge.
    const float rowWidth = housesPerRow * houseWidth + (housesPerRow - 1) * spaceBetweenHouses;
    const float firstHouseLeft = GetScreenWidth() - rightMargin - rowWidth;
    const float topRowTop = 140.0f;
    const float bottomRowTop = GetScreenHeight() - bottomMargin - houseHeight;

    struct HouseRow
    {
        float top;
        WallSide doorSide;
    };
    const HouseRow houseRows[] =
    {
        { topRowTop,    WallSide::Bottom },   // top neighbourhood, doors facing down
        { bottomRowTop, WallSide::Top }       // bottom neighbourhood, doors facing up
    };

    // Numbered from left to right
    int houseNumber = 1;
    for (const HouseRow& row : houseRows)
    {
        for (int column = 0; column < housesPerRow; ++column)
        {
            const float houseLeft = firstHouseLeft + column * (houseWidth + spaceBetweenHouses);
            const std::string houseName = "House_" + std::to_string(houseNumber);

            buildings.emplace_back(houseName, BuildingType::House, Rectangle{ houseLeft, row.top, houseWidth, houseHeight }, row.doorSide);
            ++houseNumber;
        }
    }

    // ---- Bakery: a small building halfway between the factory and the first house, door facing down ----
    const float bakeryWidth = 100.0f;
    const float bakeryHeight = 70.0f;
    const float bakeryTop = 90.0f;   // high enough that the way from the houses to the factory passes under it
    const float bakeryLeft = (factoryRightEdge + firstHouseLeft) / 2.0f - bakeryWidth / 2.0f; // btween factory and first building
    buildings.emplace_back("Bakery", BuildingType::Bakery, Rectangle{ bakeryLeft, bakeryTop, bakeryWidth, bakeryHeight }, WallSide::Bottom);
    // The oven is in the back left corner, the front desk is just behind the door.
    const float distanceFromWalls = 15.0f;
    Building& bakery = buildings.back();
    bakery.SetBakeryLocations({ bakeryLeft + distanceFromWalls, bakeryTop + distanceFromWalls }, { bakery.GetDoorPosition().x, bakeryTop + bakeryHeight - distanceFromWalls });
}

void World::CreateCharacters()
{
    // Handcraft each character here
	Schedule annaSchedule;
	annaSchedule.workStartHour = 8;
	annaSchedule.workEndHour = 16;
    SpawnCharacterAtHome("Anna",  SKYBLUE, "House_1", "Factory", annaSchedule, 500);

    // Clara is the baker. She works one hour longer than Anna, so the bakery is still open when Anna finishes.
    Schedule claraSchedule;
    claraSchedule.workStartHour = 10;
    claraSchedule.workEndHour = 18;
    SpawnCharacterAtHome("Clara", LIME, "House_2", "Bakery", claraSchedule, 500);

    // still placeholders
    SpawnCharacterAtHome("Alex",   ORANGE,  "House_3", "Factory");
    SpawnCharacterAtHome("Bob", VIOLET,  "House_4", "Factory");
}

void World::SpawnCharacterAtHome(const std::string& name, Color bodyColor, const std::string& houseName, const std::string& workplaceName, const Schedule& schedule, int startingMoney)
{
    // Assign the character to its house, by the houses name
    Building* house = nullptr;
    for (Building& building : buildings)
    {
        if (building.GetName() == houseName)
        {
            house = &building;
            break;   
        }
    }

    // A mistake in the house name: the character is still created, in the middle of the window,
    // and a warning in the console says which name was wrong.
    if (house == nullptr)
    {
        TraceLog(LOG_WARNING, "WORLD: there is no house called %s, so %s has no home", houseName.c_str(), name.c_str());
        Character& homelessCharacter = SpawnCharacter(name, { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f }, bodyColor, schedule, startingMoney);
        homelessCharacter.SetWorkplaceName(workplaceName);
        return;
    }

    // The house gets its owner
    house->SetOwnerName(name);

    // Spawn the character at the entrace
    Character& character = SpawnCharacter(name, house->GetEntrancePosition(), bodyColor, schedule, startingMoney);

	// And it gets its job, by the building's name
    character.SetWorkplaceName(workplaceName);
}

Character& World::SpawnCharacter(const std::string& name, Vector2 position, Color bodyColor, const Schedule& schedule, int startingMoney)
{
    // std::make_unique creates the Character and wraps it in a unique_ptr,
    // *this is the World itself: every character knows the world it lives in.
    characters.push_back(std::make_unique<Character>(*this, name, position, bodyColor, schedule, startingMoney));

    // back() is the last element of the list, which is the character we just added.
    // The * turns the unique_ptr into the Character it points to.
    return *characters.back();
}

// Updates the whole world
void World::Update(float deltaTime)
{

	// ---- Input ----

    // Speed of time: 0 doubles it, 9 halves it (the clock keeps it between x1 and x16).
    if (IsKeyPressed(KEY_ZERO))
    {
        clock.SpeedUp();
    }
    if (IsKeyPressed(KEY_NINE))
    {
        clock.SlowDown();
    }
    // Test only: B is a customer who enters the bakery, until the characters can do it themselves.
    if (IsKeyPressed(KEY_B))
    {
        const Building* bakery = FindBuildingByName("Bakery");
        if (bakery != nullptr && bakery->IsOpen())
        {
            CallWorkersOf(*bakery);
        }
    }


    // ---- Simulation ----
    // thep the time, if a fare took too long its stepTime is limited to 0.1 seconds
    const float stepTime = std::min(deltaTime, 0.1f);

	// The actual update happens in simulate steps, so faster time makes everything happen faster.
    for (int step = 0; step < clock.GetSpeedMultiplier(); ++step)
    {
        SimulateStep(stepTime);
    }
}

// the whole updates are moved in here so time simulation can happen separate of the render
void World::SimulateStep(float deltaTime)
{
    // ---- Time ----
    clock.Advance(deltaTime);

    // ---- AI ----
    // Every controller runs its state machine first. A state may give its character a new order
    for (const std::unique_ptr<Character>& character : characters)
    {
        character->GetController().Update(deltaTime);
    }

    // ---- Movement ----
    
    // Compute steering for every character before anybody moved
    std::vector<SteeringOutput> steeringOutputs;
    steeringOutputs.reserve(characters.size());   // make room once, instead of growing the list one by one

    for (const std::unique_ptr<Character>& character : characters)
    {
        steeringOutputs.push_back(character->ComputeSteering()); // the one that actually computes
    }
    // and then apply it
    for (std::size_t index = 0; index < characters.size(); ++index)
    {
        characters[index]->ApplySteering(steeringOutputs[index], deltaTime);
    }

    // ---- Needs ----
    // Once per game hour decrease hunger and rest
    if (clock.HasJustStartedNewHour())
    {
        for (const std::unique_ptr<Character>& character : characters)
        {
            character->OnHourPassed();
        }
    }
}

void World::Draw() const
{
    // Erase the previous frame.
    ClearBackground(backgroundColor);

    // The buildings 
    for (const Building& building : buildings)
    {
        building.Draw();
    }

    // The characters 
    for (const std::unique_ptr<Character>& character : characters)
    {
        character->Draw();
    }

    // The clock and the debug text are drawn last so they stay on top of everything else.
    DrawClock();
    DrawDebugInformation();
}

const GameClock& World::GetClock() const
{
    return clock;
}

Building* World::FindBuildingByName(const std::string& name)
{
    // find it by name
    for (Building& building : buildings)
    {
        if (building.GetName() == name)
        {
            return &building;   // & gives the address 
        }
    }

    // wrong name
    return nullptr;
}

const Building* World::FindHomeOf(const Character& character)
{
    for (Building& building : buildings)
    {
		// CHecks if the building is a house, and if it is owned by this character
        const bool isHouse = building.GetType() == BuildingType::House;
        const bool isOwnedByThisCharacter = building.HasOwner() && building.GetOwnerName() == character.GetName();

        if (isHouse && isOwnedByThisCharacter)
        {
            return &building;
        }
    }

    // This character does not own any house.
    return nullptr;
}

Building* World::FindWorkplaceOf(const Character& character)
{
    // No job
    if (character.GetWorkplaceName().empty())
    {
        return nullptr;
    }

    // The workplace is found by its name, like any other building.
    return FindBuildingByName(character.GetWorkplaceName());
}

void World::CallWorkersOf(const Building& building)
{
    for (const std::unique_ptr<Character>& character : characters)
    {
        if (character->GetWorkplaceName() == building.GetName())
        {
            character->GetController().SetCalled(true);
        }
    }
}

void World::SendEveryoneToWork(bool shouldRun)
{
    for (const std::unique_ptr<Character>& character : characters)
    {
        character->GetController().GoToWork();
    }
}

void World::SendEveryoneHome(bool shouldRun)
{
    for (const std::unique_ptr<Character>& character : characters)
    {
        character->GetController().GoHome(shouldRun);
    }
}

void World::DrawClock() const
{
    const int rightMargin = 10;   // pixels between the text and the right edge of the window

    // day and time in 24 hour format. %02d writes at least 2 digits, so 7:05 shows as 07:05.
    const char* timeText = TextFormat("Day %d   %02d:%02d", clock.GetDay(), clock.GetHour(), clock.GetMinute());
    const int timeFontSize = 30;
    const int timeLeft = GetScreenWidth() - MeasureText(timeText, timeFontSize) - rightMargin;   // right aligned
    DrawText(timeText, timeLeft, 10, timeFontSize, DARKGRAY);

    // the speed of time and its keys.
    const char* speedText = TextFormat("Speed x%d   (9 slower, 0 faster)", clock.GetSpeedMultiplier());
    const int speedFontSize = 20;
    const int speedLeft = GetScreenWidth() - MeasureText(speedText, speedFontSize) - rightMargin;
    DrawText(speedText, speedLeft, 45, speedFontSize, GRAY);
}

void World::DrawDebugInformation() const
{
    // Layout shared by every line of text.
    const int textLeft = 10;      // pixels from the left edge of the window
    const int firstLineTop = 10;  // pixels from the top edge of the window
    const int lineHeight = 30;    // vertical distance between two lines of text
    const int fontSize = 20;

   

    // Frame rate in the top right corner, under the clock.
    DrawFPS(GetScreenWidth() - 100, 80);
}
