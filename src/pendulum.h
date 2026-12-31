#pragma once

#include "hang.h"

namespace web_hang {

// Up and down the web. `distance` is that to the anchor, which is not the length of the web when
// something is in his way
void Reel(const Hero& hero, Hang& hang, float distance, float seconds);

// The web is only a length: he gets a velocity that keeps him on a sphere around the anchor
Vector Swing(const Hero& hero, Hang& hang, const Vector& to_anchor, Vector velocity, float seconds);

// The way he swings, or to the enemy while a shot goes out
void Turn(const Hero& hero, Hang& hang, const Vector& to_anchor, float seconds);

// From which speed on a hang is a web swing
float GetSwingSpeed(const Hang& hang);

}  // namespace web_hang
