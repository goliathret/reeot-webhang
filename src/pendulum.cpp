#include "pendulum.h"

#include "controls.h"
#include "settings.h"
#include "tuning.h"

namespace web_hang {

using reeot::Clamp;
using reeot::Dot;
using reeot::Exp;
using reeot::GetDirection;
using reeot::GetLength;
using reeot::Max;
using reeot::Min;
using reeot::engine::Action;

float GetSwingSpeed(const Hang& hang) {
  // On a short web he turns around before he gets fast
  return Min(settings::fast_swing_speed.GetFloat() * kSwingShare,
             reeot::Sqrt(2.0f * kGravity * hang.length) * kShortSwing);
}

void Reel(const Hero& hero, Hang& hang, float distance, float seconds) {
  const bool is_down = hero.IsHeld(controls::down);
  const bool is_up = hero.IsHeld(controls::up);
  hang.can_reel |= !is_down && !is_up;

  float speed = 0.0f;
  if (hang.can_reel && is_down != is_up) {
    speed = is_down ? settings::reel_speed.GetFloat() : -settings::reel_speed.GetFloat();
  }
  const float change = kReelForce * seconds;
  hang.reel += Clamp(speed - hang.reel, -change, change);

  const float longest = Max(Min(distance + hero.GetHeight() - kRoom, kWebLength), kLeastLength);
  float length = hang.length + hang.reel * seconds;
  if (hang.reel < 0.0f && length < Max(distance - kSlack, kLeastLength)) {
    length = Max(Min(hang.length, distance - kSlack), kLeastLength);
    hang.reel = 0.0f;
  } else if (hang.reel > 0.0f && length > distance + kSlack) {
    length = Min(hang.length, distance + kSlack);
    hang.reel = 0.0f;
  }
  if (length > longest) {
    length = longest;
    hang.reel = Min(hang.reel, 0.0f);
  }
  hang.length = length;
}

Vector Swing(const Hero& hero, Hang& hang, const Vector& to_anchor, Vector velocity,
             float seconds) {
  const float distance = GetLength(to_anchor);
  const Vector along = GetDirection(to_anchor, kUp);
  const Vector stick = hero.GetStick(along);
  const bool is_steered = Dot(stick, stick) > 0.0f;

  const float wanted = hero.IsHeld(Action::kSwing) ? 1.0f : 0.0f;
  hang.fast += Clamp(wanted - hang.fast, -kFastRamp * seconds, kFastRamp * seconds);
  const float top_speed = reeot::Lerp(settings::swing_speed.GetFloat(),
                                      settings::fast_swing_speed.GetFloat(), hang.fast);

  // The more level the web, the less he can push. Else the stick would hold him up at the ceiling
  const float push = top_speed * kPush * Clamp(along.y, 0.0f, 1.0f);
  const float speed_before = GetLength(velocity);
  velocity = velocity + (stick * push - kUp * kGravity) * seconds;
  if (along.y < kHighest) {
    velocity.y = Min(velocity.y, 0.0f);
  }
  velocity = velocity - along * Dot(velocity, along);
  velocity = velocity * Exp(-(is_steered ? kDragSteered : kDragFree) * seconds);

  // Only what the stick adds is limited. A hang that begins fast stays fast for a while
  const float speed = GetLength(velocity);
  const float limit = Max(top_speed, speed_before * Exp(-kDragFree * seconds));
  if (speed > limit) {
    velocity = velocity * (limit / speed);
  }

  const float pull = Clamp((distance - hang.length) * kWebShare / seconds, -kWebPull, kWebPull);
  hang.velocity = velocity + along * (pull - hang.reel);
  return hang.velocity;
}

void Turn(const Hero& hero, Hang& hang, const Vector& to_anchor, float seconds) {
  if (hang.shot > 0.0f) {
    hang.shot -= seconds;
    hero.GoOnTurning(seconds);
    return;
  }
  const Vector up = GetDirection(to_anchor, kUp);
  const reeot::engine::Directions now = reeot::engine::GetDirections();
  const Vector way = {hang.velocity.x, 0.0f, hang.velocity.z};
  Vector front = GetLength(way) > kLeastSpeedToTurn ? way : now.front;
  front = front - up * Dot(front, up);
  if (GetLength(front) < 0.1f) {
    front = now.up - up * Dot(now.up, up);  // he looked along the web
  }
  hero.Turn(GetDirection(front, {0.0f, 0.0f, 1.0f}), up, kTurnSpeed, seconds);
}

}  // namespace web_hang
