// Kinematic.h : the movement data of anything that moves, ported from the steering assignment.
//
// The Character keeps one Kinematic. The steering behaviors (step 3 and 5) read it
// to decide how to accelerate, and Character::Update (step 3) changes it every frame.

#pragma once

#include "raylib.h"   // Vector2

struct Kinematic
{
    // Where the centre of the character is, in pixels from the top left corner of the window.
    Vector2 position = { 0.0f, 0.0f };

    // How fast and in which direction the character moves, in pixels per second.
    // Stays at zero until step 3, when the character starts moving.
    Vector2 velocity = { 0.0f, 0.0f };

    // Which way the character faces, in radians, always kept between -PI and PI.
    // 0 means facing right. Because y points down on screen, a bigger angle turns clockwise:
    // PI / 2 faces down, -PI / 2 faces up, PI (or -PI) faces left.
    float orientation = 0.0f;
};
