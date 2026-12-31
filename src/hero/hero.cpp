#include "hero.h"

#include "../animation/hang_poses.h"
#include "hero_functions.h"
#include "hero_layout.h"
#include "web_rope.h"

namespace hero {

namespace engine = reeot::engine;

using namespace layout;

using reeot::Array;
using reeot::At;
using reeot::BigU32;
using reeot::BigVector;

namespace {

constexpr float kLeastStick = 0.1f;  // Less than this is a stick at rest
constexpr float kLeastPress = 0.1f;  // The same for triggers and buttons

struct Originals {
  Array<uint32_t, hang_poses::kPoseCount> poses = {};
  uint32_t shot = 0;
};
Array<Originals, 2> originals;  // One for each player

void Exchange(BigU32& place, uint32_t& original, uint32_t replacement, bool is_on) {
  if (replacement == kReeotNoAnimation) {
    return;
  }
  if (is_on && place != replacement) {
    original = place;
    place = replacement;
  } else if (!is_on && place == replacement) {
    place = original;
  }
}

}  // namespace

void SetGravity(double gravity) {
  call::kSetOwnGravity(gravity);
}

Hero Hero::GetShooting(uint32_t shooter) {
  return Hero(At<BigU32>(shooter + kShooterHero));
}

States Hero::GetStates() const {
  const uint32_t slot = U32(kSlots);
  if (slot == 0) {
    return {kNoState, kNoState};  // messages come before his first state
  }
  return {At<reeot::BigU16>(slot), At<reeot::BigU16>(slot + 2)};
}

void Hero::SetState(State state) const {
  call::kSetNextState(address_, state);
}

uint32_t Hero::GetPlayer() const {
  return U32(kPlayer) & 1;
}

bool Hero::IsMainLayer() const {
  return U8(kLayer) == 0;
}

bool Hero::IsFree() const {
  return U32(kIsStunned) == 0 && U32(kIsFrozen) == 0 && U32(kExternalControl) == 0 &&
         U32(kWalkMode) == kWalkNormal && (U8(kDeathFlags) & kIsDying) == 0 &&
         (U8(kNodeFlags) & kIsHeldByNode) == 0 && !IsOnAutopilot();
}

bool Hero::IsOnAutopilot() const {
  return (U8(kAutopilotFlags) & kIsOnAutopilot) != 0;
}

bool Hero::CanSwing() const {
  const uint8_t ability = At<uint8_t>(kSwingAbility);
  const uint8_t needed = At<BigU32>(kAbilityLock) == 0 ? 1 : 124;
  return (ability & 2) == 0 && (ability & needed) != 0;
}

bool Hero::CanCrawl() const {
  return call::kIsAbilityUnlocked(kAbilityCrawl);
}

bool Hero::IsPressed(engine::Action action) const {
  return engine::IsPressed(action, U32(kInputMask));
}

bool Hero::IsHeld(engine::Action action) const {
  return engine::GetInput(action, U32(kInputMask)) > kLeastPress;
}

bool Hero::IsPressed(const reeot::Control& control) const {
  return engine::IsPressed(control, U32(kInputMask));
}

bool Hero::IsHeld(const reeot::Control& control) const {
  return engine::IsHeld(control, U32(kInputMask));
}

Vector Hero::GetStick(const Vector& up) const {
  if (IsOnAutopilot()) {
    return {};  // it would point along his path
  }
  BigVector way = Vector();
  const BigVector plane = up;
  reeot::BigF32 amount = 0.0f;
  call::kGetStickDirection(&way, address_, &plane, &amount);
  const float moved = amount;
  return moved >= kLeastStick ? Vector(way) * reeot::Min(moved, 1.0f) : Vector();
}

float Hero::GetHeight() const {
  call::kUpdateHeight(address_);
  return F32(kHeight);
}

void Hero::Turn(const Vector& front, const Vector& up, float speed, float seconds) const {
  const BigVector to_front = front;
  const BigVector to_up = up;
  call::kSetTurn(address_ + kTurn, &to_front, &to_up);
  F32(kTurnSpeedFront) = speed;
  F32(kTurnSpeedUp) = speed;
  GoOnTurning(seconds);
}

void Hero::GoOnTurning(float seconds) const {
  call::kUpdateTurn(address_ + kTurn, seconds, engine::kSelf);
}

void Hero::PrepareHang() const {
  At<BigU32>(U32(kPhysicContexts) + kHang * 4) = kHangingContext;
}

void Hero::StopForces() const {
  U8(kPhysicFlags) &= uint8_t(~kPhysicForces);
}

void Hero::SetFallVelocity(const Vector& velocity) const {
  Vec(kFallVelocity) = velocity;
}

void Hero::AllowDoubleJump() const {
  U8(kJumpFlags) |= kCanDoubleJump;
}

void Hero::ShootWeb(const Vector& to) const {
  WebData web = {};
  const BigVector end = to;
  kInitWeb(&web);
  web.marks |= kWebKeepsSpeed;
  web.fade_time = kWebFade;
  kInitWebEndOnBone(&web.hand, U32(kHandle), U32(kHandBone), 0, 2);
  kInitWebEndAtPoint(&web.point, &end);

  kReleaseWeb(U32(kWeb));
  U32(kWeb) = kCreateWeb(&web);
  U8(kSwingMarks) &= uint8_t(~kIsLeftHand);
}

void Hero::ReleaseWeb() const {
  kReleaseWeb(U32(kWeb));
  U32(kWeb) = engine::kNoObject;
}

void Hero::PlayHangPose() const {
  const uint32_t pose = At<BigU32>(U32(kAnimationTable) + kHangAnimation);
  call::kPlayAnimation(address_ + kAnimations, kAnimationSet, pose, kTellsEnd, 2, kBlendTime, 0.0,
                       1.0, 1.0, 3);
}

void Hero::SetHangPoses(bool are_turned) const {
  const uint32_t table = U32(kAnimationTable);
  if (table == 0) {
    return;
  }
  Array<uint32_t, hang_poses::kPoseCount>& usual = originals[GetPlayer()].poses;
  for (uint32_t i = 0; i < usual.GetSize(); ++i) {
    Exchange(At<BigU32>(table + kHangAnimation + i * 4), usual[i],
             hang_poses::GetPose(hang_poses::Pose(i)), are_turned);
  }
}

void Hero::SetHangShot(bool is_on) const {
  uint32_t& usual = originals[GetPlayer()].shot;
  BigU32& place = U32(kShooter + kSwingShots);
  Exchange(place, usual, hang_poses::GetShot(is_on ? uint32_t(place) : usual), is_on);
}

void Hero::ShootAtEnemies() const {
  uint32_t shot = kPlainShot;
  if (call::kIsAbilityUnlocked(kAbilityStrongestShot)) {
    shot += 2;
  } else if (call::kIsAbilityUnlocked(kAbilityStrongShot)) {
    shot += 1;
  }
  U32(kShotAttack) = shot;
  call::kStartShot(address_ + kShooter);
}

void Hero::StopShooting() const {
  call::kStopShot(address_ + kShooter, 1);
}

void Hero::AimWithCamera() const {
  Array<BigVector, 3> directions = {};
  call::kGetCameraDirections(GetCameraManager(), &directions, 0);
  const Vector front = reeot::GetDirection(directions[2], {});
  if (reeot::Dot(front, front) > 0.0f) {
    Vec(kAim) = front;
  }
}

uint32_t Hero::GetSwingShot() const {
  const uint32_t kind = U32(kShooter + kShooterKind);
  if (kind == 2 || kind == 3) {
    return 0;
  }
  const bool is_left = (U8(kSwingMarks) & kIsLeftHand) != 0;
  return U32(kShooter + kSwingShots + (is_left ? 4 : 0));
}

void Hero::ForgetAttacks() const {
  __builtin_memset(&U8(kAttackHeld), 0, kAttackHeldSize);
  __builtin_memset(&U8(kAttackPresses), 0, kAttackPressesSize);
}

uint32_t Hero::GetCameraManager() const {
  uint32_t player = U32(kPlayer);
  player = player == 2 ? uint32_t(At<BigU32>(kPlayedHero)) : player;
  return At<BigU32>(kCameras + kCameraSize * player);
}

void Hero::SetCloseUp(bool is_on) const {
  const uint32_t entries = U32(kCameraEntries);
  if (entries == 0) {
    return;
  }
  auto entry = At<call::CameraEntry>(entries + kStandingStill * sizeof(call::CameraEntry));
  entry.in_type = 0;  // it glides in, his own entry would cut
  entry.out_time = 0.8f;
  (is_on ? call::kAddCamera : call::kRemoveCamera)(GetCameraManager(), &entry);
}

bool Hero::IsLookingAround() const {
  return engine::GetInput(engine::Action::kLookX, kCameraMask) != 0.0f ||
         engine::GetInput(engine::Action::kLookY, kCameraMask) != 0.0f;
}

void Hero::StartCrawl(const engine::Hit& hit) const {
  const BigVector position = hit.place;
  const BigVector normal = hit.normal;
  const uint32_t type = (hit.surface & kSurfaceFloor) != 0
                            ? kCrawlOnFloor
                            : call::kGetCrawlType(hit.surface, &normal);
  call::kStartCrawl(address_, &position, &normal, type, 0);
}

Vector Hero::GetCrawlNormal() const {
  return Vec(kCrawlNormal);
}

void Hero::DropFromCeiling() const {
  call::kStartCrawlToJump(address_);
}

bool Hero::IsSwingSlow() const {
  return (U8(kSwingMarks) & kIsSwingSlow) != 0;
}

Vector Hero::GetSwingAnchor() const {
  return Vec(kSwingAnchor);
}

void Hero::TakeSwingWeb() const {
  ReleaseWeb();
  U32(kWeb) = uint32_t(U32(kSwingWeb));
  U32(kSwingWeb) = engine::kNoObject;
  U8(kSwingFlags) &= uint8_t(~kHasSwingPhysics);
}

void Hero::StartSwing(const Vector& anchor, float length) const {
  ReleaseSwingWeb();
  U32(kSwingWeb) = uint32_t(U32(kWeb));
  U32(kWeb) = engine::kNoObject;

  F32(kSwingLength) = length - kHandHeight;
  constexpr uint32_t kPlaces[] = {kSwingPivot, kSwingAnchor, kSwingTarget, kSwingFrom};
  for (const uint32_t place : kPlaces) {
    Vec(place) = anchor;
  }
  Vec(kSwingTargetWay) = Vector();
  U32(kSwingObject) = engine::kNoObject;
  F32(kSwingBlend) = 0.0f;
  U32(kSwingPhase) = 1;
  call::kInitSwingPhysics(address_);
}

void Hero::ReleaseSwingWeb() const {
  kReleaseWeb(U32(kSwingWeb));
  U32(kSwingWeb) = engine::kNoObject;
  U8(kSwingFlags) &= uint8_t(~kHasSwingPhysics);
}

}  // namespace hero
