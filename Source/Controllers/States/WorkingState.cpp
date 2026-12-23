#include "Controllers/States/WorkingState.h"
#include "Controllers/AIController.h"
#include "Controllers/Tasks/Task_MoveTo.h"   // the task that walks the character somewhere
#include "Character/Character.h"
#include "World/World.h"                     // to find the workplace (World.h also brings Building.h)
#include "Controllers/Tasks/Task_AssemblyLineWork.h"   // works at the assembly line for a while
#include "Controllers/Tasks/Task_CollectMoney.h"       // gets paid
#include "Controllers/Tasks/Task_SetBakeryOpen.h"      // opens or closes the bakery
#include "Controllers/Tasks/Task_BakeBread.h"          // bakes until a customer calls
#include "Controllers/Tasks/Task_EatBread.h"           // fills the hunger



/// <summary>
/// The behavior tree of a factory worker:
///   Sequence
///    |-- Task_MoveTo: the factory door (the entrance, just outside)
///    |-- Task_MoveTo: a spot inside the factory
/// "static" means this function is only visible inside this file.
/// </summary>
static std::unique_ptr<BehaviorTreeNode<AIController>> CreateFactoryWorkerTree(const Building& factory)
{
    // The root: a Sequence runs its children one after the other.
    auto root = std::make_unique<Sequence<AIController>>();

    // 1. Walk to the factory door.
    root->AddChild(std::make_unique<Task_MoveTo>(factory.GetEntrancePosition()));

    // 2. Walk in, to one of the assembly lines. It is picked here, when the tree is built, so every shift picks again.
    root->AddChild(std::make_unique<Task_MoveTo>(factory.GetRandomAssemblyLineLocation()));

    // 3. Work there.
    root->AddChild(std::make_unique<Task_AssemblyLineWork>(8*60,2,3));

    // 4. Get paid.
    root->AddChild(std::make_unique<Task_CollectMoney>(100));

    // 5. Leave the factory: back out to the entrance.
    root->AddChild(std::make_unique<Task_MoveTo>(factory.GetEntrancePosition()));

    return root;
}


/// <summary>
/// The behavior tree of the baker: open the bakery, bake and sell until the shift is over, eat, close the bakery.
/// </summary>
static std::unique_ptr<BehaviorTreeNode<AIController>> CreateBakerTree(Building& bakery)
{
    // ---- One round: bake until a customer calls, then sell at the front desk ----
    auto bakeAndSell = std::make_unique<Sequence<AIController>>();
    bakeAndSell->AddChild(std::make_unique<Task_MoveTo>(bakery.GetOvenLocation()));
    bakeAndSell->AddChild(std::make_unique<Task_BakeBread>());
    bakeAndSell->AddChild(std::make_unique<Task_MoveTo>(bakery.GetFrontDeskLocation()));
    bakeAndSell->AddChild(std::make_unique<Task_CollectMoney>(10));   // the price of one bread

    // ---- The question that ends the rounds ----
    auto isShiftOver = [](AIController& controller)
        {
            const Character& character = controller.GetCharacter();
            return character.GetWorld().GetClock().GetHour() >= character.GetSchedule().workEndHour;
        };

    // ---- The whole shift ----
    auto root = std::make_unique<Sequence<AIController>>();

    // 1. Enter and open the bakery.
    root->AddChild(std::make_unique<Task_MoveTo>(bakery.GetEntrancePosition()));
    root->AddChild(std::make_unique<Task_MoveTo>(bakery.GetFrontDeskLocation()));
    root->AddChild(std::make_unique<Task_SetBakeryOpen>(bakery, true));

    // 2. Bake and sell, again and again, until the shift is over.
    root->AddChild(std::make_unique<LoopUntil<AIController>>(isShiftOver, std::move(bakeAndSell)));

    // 3. Back to the front desk, and eat a bread there. Not at 17:00 sharp, because the hourly hunger decrease comes in that same moment.
    root->AddChild(std::make_unique<Task_MoveTo>(bakery.GetFrontDeskLocation()));
    root->AddChild(std::make_unique<Task_EatBread>());

    // 4. Leave and close the bakery.
    root->AddChild(std::make_unique<Task_MoveTo>(bakery.GetEntrancePosition()));
    root->AddChild(std::make_unique<Task_SetBakeryOpen>(bakery, false));

    return root;
}


WorkingState* WorkingState::Instance()
{
    // The singleton
    static WorkingState instance;
    return &instance;
}

void WorkingState::Enter(AIController& controller)
{
    Character& character = controller.GetCharacter();

    // The World knows the buildings, the character knows its World.
    Building* workplace = character.GetWorld().FindWorkplaceOf(character);
    if (workplace == nullptr)
    {
        TraceLog(LOG_WARNING, "AI: %s has no workplace to go to", character.GetName().c_str());
        return;
    }

    // The right tree for the job. The type of the workplace tells which job it is.
    if (workplace->GetType() == BuildingType::Factory)
    {
        controller.RunBehaviorTree(CreateFactoryWorkerTree(*workplace));
    }
    else if (workplace->GetType() == BuildingType::Bakery)
    {
        controller.RunBehaviorTree(CreateBakerTree(*workplace));
    }
    else
    {
        TraceLog(LOG_WARNING, "AI: there is no behavior tree yet for %s's job", character.GetName().c_str());
    }
}

void WorkingState::Execute(AIController& controller, float deltaTime)
{
    // The tree does the work: one tick per update.
    controller.UpdateBehaviorTree(deltaTime);
}

void WorkingState::Exit(AIController& controller)
{
    controller.StopBehaviorTree();
}

const char* WorkingState::GetName() const
{
    return "Working";
}
