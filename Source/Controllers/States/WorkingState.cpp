#include "Controllers/States/WorkingState.h"
#include "Controllers/AIController.h"
#include "Controllers/Tasks/Task_MoveTo.h"   // the task that walks the character somewhere
#include "Character/Character.h"
#include "World/World.h"                     // to find the workplace (World.h also brings Building.h)
#include "Controllers/Tasks/Task_AssemblyLineWork.h"   // works at the assembly line for a while
#include "Controllers/Tasks/Task_CollectMoney.h"       // gets paid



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
    const Building* workplace = character.GetWorld().FindWorkplaceOf(character);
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
