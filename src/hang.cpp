#include "hang.h"

#include "ceiling.h"
#include "close_up.h"
#include "controls.h"
#include "pendulum.h"
#include "transitions.h"
#include "tuning.h"

namespace web_hang {

using reeot::Dot;
using reeot::GetDirection;
using reeot::GetLength;
using reeot::Min;
using reeot::engine::Action;

namespace {

reeot::Array<Hang, 2> hangs;  // one for each player
bool is_mod_on = true;

}  // namespace

Hang& GetHang(const Hero& hero) {
  return hangs[hero.GetPlayer()];
}

bool IsOn() {
  return is_mod_on;
}

void SetOn(bool is_on) {
  is_mod_on = is_on;
}

void EnterHang(const Hero& hero) {
  hero.StopShooting();

  Hang& hang = GetHang(hero);
  hang.velocity = reeot::engine::GetVelocity();
  hero::SetGravity(0.0);
  hero.StopForces();
  hero.AllowDoubleJump();

  hero.PlayHangPose();
  hero.SetHangShot(true);

  if (!hang.has_web) {
    hero.ShootWeb(hang.anchor);
  }
  hang.has_web = false;
  hang.is_dropping = false;
}

void ExitHang(const Hero& hero) {
  Hang& hang = GetHang(hero);
  SetCloseUp(hero, hang, false);
  hero.StopShooting();
  hero.SetHangShot(false);
  hero.ReleaseWeb();
  hero::SetGravity(kFallGravity);
  hero.SetFallVelocity(hang.velocity);
}

void UpdateHang(const Hero& hero, float seconds) {
  hero.ForgetAttacks();  // the buttons do something else here

  if (!IsOn() || hero.IsOnAutopilot() || hero.IsPressed(controls::hang)) {
    hero.SetState(hero::kFall);
    return;
  }
  if (hero.IsPressed(Action::kJump)) {
    hero.SetState(hero::kDoubleJump);
    return;
  }
  if (!(seconds > 0.0f)) {
    return;
  }
  seconds = Min(seconds, kLongestStep);

  Hang& hang = GetHang(hero);
  const Vector place = reeot::engine::GetPosition();
  const Vector to_anchor = hang.anchor - place;
  const float distance = GetLength(to_anchor);
  if (reeot::Abs(distance - hang.length) > kLost || !IsHeld(hang)) {
    hero.SetState(hero::kFall);
    return;
  }

  if (hero.IsPressed(Action::kWebShot)) {
    hero.ShootAtEnemies();
    hang.shot = kShotTime;
  }

  Reel(hero, hang, distance, seconds);
  if ((hang.reel < 0.0f || hero.IsHeld(controls::up)) && hang.can_reel &&
      distance < kLeastLength + kReach && TryCrawl(hero, place)) {
    return;
  }

  const Vector velocity = Swing(hero, hang, to_anchor, reeot::engine::GetVelocity(), seconds);
  reeot::engine::SetVelocity(velocity);

  // Going up or down the web is no swing
  const Vector along = GetDirection(to_anchor, kUp);
  const float speed = GetLength(velocity - along * Dot(velocity, along));
  if (TrySwing(hero, hang, speed)) {
    return;
  }
  Turn(hero, hang, to_anchor, seconds);
  UpdateCloseUp(hero, hang, speed, seconds);
}

}  // namespace web_hang
