# CMakeLists.txt : the build description for the FSNCPP game AI project.
# Visual Studio reads this file directly when you use "File > Open > Folder...",
# so there is no .sln or .vcxproj to create by hand.

cmake_minimum_required (VERSION 3.14)

# Enable Hot Reload (Edit and Continue) for the Microsoft compiler when it is supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("FSNCPP")

# Use the static C++ runtime so the executable runs without extra DLL files.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Download and build raylib 5.5 automatically the first time CMake configures the project.
# This is the same approach as the RayLibGameAI steering assignment.
include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
)
FetchContent_MakeAvailable(raylib)

# Every .cpp and .h file we add to the project goes in this list.
add_executable (FSNCPP
    "Source/Main.cpp"
    "Source/World/World.h"
    "Source/World/World.cpp"
    "Source/World/Building.h"
    "Source/World/Building.cpp"
    "Source/Character/Character.h"
    "Source/Character/Character.cpp"
    "Source/Steering/Kinematic.h"
    "Source/Steering/Steering.h"
    "Source/Steering/Steering.cpp"
    "Source/StateMachine/State.h"
    "Source/StateMachine/StateMachine.h"
    "Source/Controllers/AIController.h"
    "Source/Controllers/AIController.cpp"
    "Source/Controllers/States/IdleState.h"
    "Source/Controllers/States/IdleState.cpp"
    "Source/Controllers/States/WalkState.h"
    "Source/Controllers/States/WalkState.cpp"
    "Source/Controllers/States/RunState.h"
    "Source/Controllers/States/RunState.cpp"
    "Source/Controllers/States/WorkingState.h"
    "Source/Controllers/States/WorkingState.cpp"
    "Source/Controllers/States/AtHomeState.h"
    "Source/Controllers/States/AtHomeState.cpp"
    "Source/Controllers/States/SleepingState.h"
    "Source/Controllers/States/SleepingState.cpp"
    "Source/Controllers/States/DailyScheduleGlobalState.h"
    "Source/Controllers/States/DailyScheduleGlobalState.cpp"
    "Source/Core/GameClock.h"
    "Source/Core/GameClock.cpp"
    "Source/Controllers/DecisionTree.h" 
    "Source/Data/Schedule.h" 
    "Source/Controllers/BehaviourTree.h" 
    "Source/Controllers/Tasks/Task_MoveTo.h" 
    "Source/Controllers/Tasks/Task_MoveTo.cpp" "Source/Controllers/Tasks/Task_AssemblyLineWork.h" "Source/Controllers/Tasks/Task_AssemblyLineWork.cpp" "Source/Controllers/Tasks/Task_CollectMoney.h" "Source/Controllers/Tasks/Task_CollectMoney.cpp" "Source/Controllers/Tasks/Task_SetBakeryOpen.h" "Source/Controllers/Tasks/Tast_SetBakeryOpen.cpp" "Source/Controllers/Tasks/Task_BakeBread.h" "Source/Controllers/Tasks/Task_BakeBread.cpp" "Source/Controllers/Tasks/Task_EatBread.h" "Source/Controllers/Tasks/Task_EatBread.cpp")

# Lets every file include the others starting from the Source folder,
# for example #include "World/World.h", wherever the including file is.
target_include_directories(FSNCPP PRIVATE "Source")

# Link our program against raylib (this also brings in winmm, opengl32 and the other system libraries raylib needs).
target_link_libraries(FSNCPP raylib)

# Compile with the C++20 standard.
set_property(TARGET FSNCPP PROPERTY CXX_STANDARD 20)
