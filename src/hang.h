#pragma once

#include "hero/hero.h"

namespace web_hang {

using hero::Hero;
using reeot::Vector;

constexpr Vector kUp = {0.0f, 1.0f, 0.0f};

struct Hang {
  Vector anchor;
  uint32_t object = reeot::engine::kNoObject;  // that the web holds on to, if not the level itself
  float length = 0.0f;
  float reel = 0.0f;           // speed down the web, up is negative
  float fast = 0.0f;           // how much of the trigger's speed he has
  float shot = 0.0f;           // seconds until he can turn by himself again
  float calm = 0.0f;           // seconds that he has been calm
  bool can_reel = false;       // both buttons were up since the hang began
  bool is_dropping = false;    // on his way down from a ceiling
  bool has_web = false;        // it was there before the hang began
  bool becomes_swing = false;  // until the web swing has begun
  bool is_close = false;       // the camera
  Vector velocity;
};

Hang& GetHang(const Hero& hero);

bool IsOn();
void SetOn(bool is_on);

void EnterHang(const Hero& hero);
void UpdateHang(const Hero& hero, float seconds);
void ExitHang(const Hero& hero);

}  // namespace web_hang
