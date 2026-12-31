#include "transitions.h"

#include "ceiling.h"
#include "controls.h"
#include "pendulum.h"
#include "settings.h"
#include "tuning.h"

namespace web_hang {

namespace engine = reeot::engine;

using reeot::GetLength;
using reeot::Max;
using reeot::engine::Action;

namespace {

bool CanHangFrom(uint16_t state) {
  return state == hero::kJump || state == hero::kJumpOut || state == hero::kDoubleJump ||
         state == hero::kFall || state == hero::kZipLeap || state == hero::kSwingIn ||
         state == hero::kSwing || state == hero::kSwingOut;
}

bool IsCrawl(uint16_t state) {
  return state == hero::kCrawlIdle || state == hero::kCrawlMove;
}

void StartHang(const Hero& hero) {
  hero.PrepareHang();
  hero.SetState(hero::kHang);
}

bool IsAsked(const Hero& hero) {
  return IsOn() && !hero.GetStates().IsChanging() && hero.IsPressed(controls::hang) &&
         hero.IsFree() && hero.CanSwing();
}

}  // namespace

bool TryHang(const Hero& hero) {
  if (!CanHangFrom(hero.GetStates().current) || !IsAsked(hero)) {
    return false;
  }
  const Vector place = engine::GetPosition();
  engine::Hit hit;
  if (!FindCeiling(place, hit) || hit.place.y - place.y + hero.GetHeight() < kLeastLength + kRoom) {
    return false;
  }
  GetHang(hero) = {.anchor = hit.place,
                   .object = hit.object,
                   .length = Max(hit.place.y - place.y, kLeastLength)};
  StartHang(hero);
  return true;
}

void TryDrop(const Hero& hero) {
  if (!IsCrawl(hero.GetStates().current) || !IsAsked(hero)) {
    return;
  }
  const Vector normal = hero.GetCrawlNormal();
  if (normal.y > kLevelCeiling) {
    return;
  }
  const Vector below = engine::GetPosition() + normal;
  engine::Hit ceiling;
  engine::Hit ground;
  if (!engine::Raycast(below, kUp * 2.0f, ceiling) ||
      (engine::Raycast(below, kUp * -kWebLength, ground) &&
       ceiling.place.y - ground.place.y < kDropRoom)) {
    return;
  }
  GetHang(hero) = {
      .anchor = ceiling.place, .object = ceiling.object, .is_dropping = true, .has_web = true};
  hero.DropFromCeiling();
  hero.ShootWeb(ceiling.place);
}

void UpdateDrop(const Hero& hero) {
  Hang& hang = GetHang(hero);
  const float length = GetLength(hang.anchor - engine::GetPosition());
  if (!IsOn() || length < kLeastLength || engine::GetDirections().up.y < kUpright) {
    return;
  }
  hang.length = length;
  hang.reel = Max(-engine::GetVelocity().y, 0.0f);  // so the web stops him softly
  StartHang(hero);
}

bool TryRelax(const Hero& hero) {
  const hero::States states = hero.GetStates();
  if (!IsOn() || !settings::swing_to_hang.IsOn() || states.current != hero::kSwing ||
      states.IsChanging() || !hero.IsSwingSlow() || !hero.IsFree()) {
    return false;
  }
  const Vector anchor = hero.GetSwingAnchor();
  const Vector to_anchor = anchor - engine::GetPosition();
  const float length = GetLength(to_anchor);
  if (length < kLeastLength || length > kWebLength || to_anchor.y < length * kSteepWeb) {
    return false;
  }
  Hang hang = {.anchor = anchor, .length = length, .has_web = true};
  if (GetLength(engine::GetVelocity()) > GetSwingSpeed(hang) * kRelaxShare) {
    return false;
  }
  engine::Hit hit;
  if (engine::Raycast(anchor - kUp * kReach, kUp * (2.0f * kReach), hit)) {
    hang.object = hit.object;
  }
  GetHang(hero) = hang;
  hero.TakeSwingWeb();
  StartHang(hero);
  return true;
}

bool TrySwing(const Hero& hero, Hang& hang, float speed) {
  if (!settings::hang_to_swing.IsOn() || !hero.IsHeld(Action::kSwing) ||
      hang.length < kLeastSwing || speed < GetSwingSpeed(hang)) {
    return false;
  }
  hang.becomes_swing = true;
  hero.StartSwing(hang.anchor, hang.length);
  hero.SetState(hero::kSwing);
  return true;
}

bool TryCrawl(const Hero& hero, const Vector& place) {
  // It has to be about as high as the anchor: above him could be an opening
  engine::Hit hit;
  if (!FindCeiling(place, hit) || hit.place.y > GetHang(hero).anchor.y + kReach ||
      !IsCrawlCeiling(hit) || !hero.CanCrawl()) {
    return false;
  }
  hero.StartCrawl(hit);
  return true;
}

void EndChange(const Hero& hero) {
  Hang& hang = GetHang(hero);
  hang.is_dropping = false;
  if (hang.has_web) {
    hang.has_web = false;
    hero.ReleaseWeb();
  }
  if (hang.becomes_swing) {
    hang.becomes_swing = false;
    hero.ReleaseSwingWeb();
  }
}

}  // namespace web_hang
