# FSNCPP project plan

The goal: at least 4 characters live in a small town, balancing money, hunger, thirst,
sleep and friendship. Each character's life is a finite state machine (FSM). Which
state to go to next is chosen by a decision tree. "Collect money" and "Eat and drink
at a diner" are run by behavior trees. Characters text each other through a phone (SMS)
to set up meetings, and cancel if they need to eat instead. Everything is hand written,
no FSM or behavior tree libraries.

## 1. Big picture of the code

```
Source/
  Main.cpp                     window, game loop, input (speed keys)
  Core/
    GameClock.h/.cpp           game time (day, hour, minute) + time speed control
    Random.h                   small helper for random numbers
  World/
    Location.h                 a place: name, type, position, size, colour
    World.h/.cpp               all locations + all characters, update and draw
  StateMachine/                generic, reusable in later assignments
    State.h                    template State<OwnerType>: Enter, Execute, Exit, OnMessage
    StateMachine.h             template StateMachine<OwnerType>: current, previous, global state
  DecisionTree/                generic
    DecisionTreeNode.h         base node, Decision (question + yes/no child), Answer (leaf)
  BehaviorTree/                generic
    BehaviorTreeNode.h         Status {Success, Failure, Running}, base Node
    Composites.h               Sequence, Selector
    Decorators.h               Inverter, Repeat, (optional) Succeeder
    Leaves.h                   Condition (lambda) and Action (lambda)
    Blackboard.h               shared key/value data for one tree
  Messaging/
    Message.h                  sender, receiver, type, send time, meeting place + time
    Phone.h/.cpp               MessageDispatcher ("SMS"): instant and delayed delivery, prints dialogue
  Character/
    Needs.h                    hunger, thirst, energy, social, money, with decay rates
    Character.h/.cpp           owns Needs, Inventory, StateMachine, position, movement
    States/                    one file per state (see below)
    Trees/                     the decision tree and the two behavior trees
  Ui/
    DebugPanel.h/.cpp          need bars, current state, SMS log, clock and speed
```

Rule of thumb: the generic folders (`StateMachine`, `DecisionTree`, `BehaviorTree`,
`Messaging`) must never include anything from `Character` or `World`. That keeps them
reusable, which the assignment explicitly asks for.

## 2. Time

- `GameClock` turns real seconds into game minutes. At speed 1, one real second is
  one game minute, so a game day takes 24 real minutes.
- Keys: `+` / `-` double or halve the speed (0.5x up to 64x), `Space` pauses, `1` resets to 1x.
- Every system receives `gameMinutesElapsed` each frame, never raw frame time.
  This makes the time speed control affect everything at once.
- Needs decay per game hour (for example hunger +6 per hour, energy -4 per hour awake).

## 3. The character

**Needs** (0 to 100): hunger, thirst, energy (fatigue), social (loneliness), plus money
and an inventory (food, drink, shovel...). The character dies if hunger or thirst
reaches 100. A shovel could make the mine job pay more, which gives "Buy stuff" a reason.

**FSM states** (each is a class derived from `State<Character>`):

| State | What happens |
|---|---|
| `GoToState` | walks to a location, then enters the queued state (reuse Arrive from the steering assignment) |
| `WorkAtMineState` | money job 1, runs the "Collect money" behavior tree |
| `WorkAtOfficeState` | money job 2, same tree with different parameters (pay, tiredness) |
| `ShoppingState` | buy food, drinks, shovel at the store |
| `SleepAtHomeState` | restores energy |
| `EatAtDinerState` | runs the "Eat and drink" behavior tree |
| `HangOutAtBarState` | restores social, costs a little money |
| `DeadState` | final state, character turns grey |
| `CharacterGlobalState` | always runs: decays needs, checks for death, handles SMS |

**Transitions with a decision tree.** When a state finishes (or every game hour), the
character asks its decision tree "what should I do next?". Example tree:

```
Hunger > 70 or thirst > 70?
 ├─ yes: money >= meal price?  yes: Diner   no: Work (closest job)
 └─ no:  energy < 20?          yes: Sleep
         └─ no: meeting soon?  yes: Bar (or meeting place)
                └─ no: money < 50?  yes: Work
                       └─ no: food at home low?  yes: Shop   no: Bar / Work
```

The tree is built from generic `Decision` nodes holding a lambda, so it can be
changed without touching the states.

**Behavior trees.**

Collect money (work):
```
Sequence
  ├─ Condition: am I at my workplace?
  ├─ Selector
  │   ├─ Sequence: has shovel? → dig fast (Action, Running for 1 game hour)
  │   └─ dig slowly (Action, Running for 1 game hour)
  ├─ Action: receive pay
  └─ Condition: shift over or a need critical? (Failure keeps working)
```

Eat and drink at the diner:
```
Sequence
  ├─ Action: find a free table / wait in queue
  ├─ Action: order (pay)
  ├─ Selector: wait for food (Running while cooking) / leave if starving and no food
  ├─ Action: eat (hunger down)
  └─ Action: drink (thirst down)
```

## 4. Messaging (SMS)

- `Message` has sender, receiver, type (`InviteToMeet`, `AcceptMeeting`,
  `DeclineMeeting`, `CancelMeeting`, `ImAtTheMeeting`...), send time and extra info
  (place and game time of the meeting).
- `Phone` (message dispatcher) delivers right away or at a later game time
  (priority queue sorted by delivery time).
- Every message is printed in the console **and** in an on-screen chat log, e.g.
  `[Day 2 18:05] Anna -> Bob: "Bar at 20:00?"`.
- When the character's social need is high, it invites friends to a place and time.
  Each friend checks its own needs before answering.
- Before leaving for the meeting, the decision tree checks hunger/thirst. If eating is
  more urgent, the character sends `CancelMeeting` ("Sorry, I need to eat first") and
  goes to the diner instead. If two friends end up at the same store or diner, they
  greet each other (printed).

## 5. Showing it on screen

- Locations drawn as coloured rectangles with names: Home(s), Mine, Office, Store,
  Diner, Bar.
- Characters drawn as coloured circles with their name, current state and small bars
  for each need. Click a character to see its details in a side panel.
- Bottom panel: SMS dialogue log. Top bar: day, time and speed.

## 6. Milestones (build it step by step)

| # | Milestone | Done when |
|---|---|---|
| 0 | raylib window + click test | Window opens, clicks print positions ✅ (this commit) |
| 1 | `GameClock` + time speed keys + draw locations | Clock runs on screen, speed keys work |
| 2 | Generic `State` / `StateMachine` + one character with needs | Character goes Work → Sleep by hard coded rules |
| 3 | Generic decision tree, used for transitions | Character picks states by the tree, survives a few days alone |
| 4 | Generic behavior tree + "Collect money" and "Eat at diner" trees | Both activities run step by step, visible in the panel |
| 5 | `Phone` messaging + chat log | Two characters exchange printed SMS |
| 6 | Meetings: invite, accept, decline, cancel because hungry | A full meeting cycle shows in the log |
| 7 | 4+ characters with different personalities, balancing | All characters survive 7+ game days at 16x speed |
| 8 | Polish, comments, short report for the teacher | Ready to hand in |

Tip: commit after each milestone so you always have a working version to go back to.
