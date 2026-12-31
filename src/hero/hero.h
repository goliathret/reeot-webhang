#pragma once

#include <reeot/reeot.hpp>

namespace hero {

using reeot::Vector;

enum State : uint16_t {
  kJump = 8,
  kJumpOut = 9,  // Off a wall
  kDoubleJump = 11,
  kFall = 13,
  kHang = 24,  // Ours. It has a place in all tables of the game, but no code
  kZipLeap = 41,
  kSwingIn = 45,  // The web of a web swing goes out
  kSwing = 46,
  kSwingOut = 47,
  kCrawlIdle = 79,  // On a wall or a ceiling
  kCrawlMove = 80,
  kCrawlToJump = 83,  // He lets go of it
  kNoState = 0xFFFF,
};

struct States {
  uint16_t current = 0;
  uint16_t next = 0;
  bool IsChanging() const { return current != next; }
};

class Hero {
 public:
  explicit Hero(uint32_t address) : address_(address) {}

  static Hero GetShooting(uint32_t shooter);  // From the part of him that shoots webs

  States GetStates() const;
  void SetState(State state) const;
  uint32_t GetPlayer() const;  // 0 or 1
  bool IsMainLayer() const;    // The other two layers have no states

  bool IsFree() const;  // The player controls him, and not a scene, an enemy or his end
  bool IsOnAutopilot() const;
  bool CanSwing() const;
  bool CanCrawl() const;

  bool IsPressed(reeot::engine::Action action) const;  // Went down in this step
  bool IsHeld(reeot::engine::Action action) const;
  bool IsPressed(const reeot::Control& control) const;  // The same for one of the mod
  bool IsHeld(const reeot::Control& control) const;
  Vector GetStick(const Vector& up) const;  // Where it points in the picture, across `up`

  float GetHeight() const;  // From his place to the ground
  void Turn(const Vector& front, const Vector& up, float speed, float seconds) const;
  void GoOnTurning(float seconds) const;
  void PrepareHang() const;  // Before the state begins
  void StopForces() const;
  void SetFallVelocity(const Vector& velocity) const;
  void AllowDoubleJump() const;

  void ShootWeb(const Vector& to) const;
  void ReleaseWeb() const;

  void PlayHangPose() const;
  void SetHangPoses(bool are_turned) const;  // The game has its own back with every new hero
  void SetHangShot(bool is_on) const;

  void ShootAtEnemies() const;
  void StopShooting() const;
  void AimWithCamera() const;
  uint32_t GetSwingShot() const;  // With the free hand, or 0 for the special shots of the game
  void ForgetAttacks() const;     // Presses that no attack has used yet

  void SetCloseUp(bool is_on) const;  // The camera that comes near when he stands still
  bool IsLookingAround() const;

  void StartCrawl(const reeot::engine::Hit& hit) const;
  Vector GetCrawlNormal() const;
  void DropFromCeiling() const;

  bool IsSwingSlow() const;  // The game turns him upside down then
  Vector GetSwingAnchor() const;
  void TakeSwingWeb() const;
  void StartSwing(const Vector& anchor, float length) const;  // As the state 45 leaves it for 46
  void ReleaseSwingWeb() const;

 private:
  uint32_t GetCameraManager() const;

  uint8_t& U8(uint32_t offset) const { return reeot::At<uint8_t>(address_ + offset); }
  reeot::BigU32& U32(uint32_t offset) const { return reeot::At<reeot::BigU32>(address_ + offset); }
  reeot::BigF32& F32(uint32_t offset) const { return reeot::At<reeot::BigF32>(address_ + offset); }
  reeot::BigVector& Vec(uint32_t offset) const {
    return reeot::At<reeot::BigVector>(address_ + offset);
  }

  uint32_t address_;  // Of his state machine, in the memory of the game
};

void SetGravity(double gravity);

}  // namespace hero
