// A hero of the game is a state machine, and its state 24 has no code. This gives it some

#include "animation/hang_poses.h"
#include "hang.h"
#include "transitions.h"

namespace web_hang {

namespace function = reeot::function;

// The stick also takes hold of a wall, so the hang goes first
REEOT_HOOK(CheckAirToCrawl, function::eot_BaseHeroSM_CheckAirToCrawl, uint32_t,
           (uint32_t address)) {
  return TryHang(Hero(address)) ? 1 : original.Continue();
}

REEOT_HOOK(PostUpdateState, function::eot_BaseHeroSM_PostUpdateState, void,
           (uint32_t address, float seconds)) {
  const Hero hero(address);
  original.Continue();
  if (!hero.IsMainLayer()) {
    return;
  }
  hero.SetHangPoses(IsOn());

  const hero::States states = hero.GetStates();
  if (states.current == hero::kHang) {
    if (!states.IsChanging()) {
      UpdateHang(hero, seconds);
    }
  } else if (GetHang(hero).is_dropping) {
    if (states.current == hero::kCrawlToJump && !states.IsChanging()) {
      UpdateDrop(hero);
    }
  } else if (!TryRelax(hero) && !TryHang(hero)) {
    TryDrop(hero);
  }
}

REEOT_HOOK(PreEnterState, function::eot_BaseHeroSM_PreEnterState, void,
           (uint32_t address, uint32_t before)) {
  if (before == hero::kHang) {
    ExitHang(Hero(address));
  }
  original.Continue();
}

REEOT_HOOK(PostEnterState, function::eot_BaseHeroSM_PostEnterState, void, (uint32_t address)) {
  const Hero hero(address);
  original.Continue();
  const uint16_t state = hero.GetStates().current;
  if (state == hero::kHang) {
    EnterHang(hero);
  } else if (state == hero::kSwing) {
    GetHang(hero).becomes_swing = false;  // the web is the game's now
  } else if (state != hero::kCrawlToJump) {
    EndChange(hero);
  }
}

// A scene can take him over at once, without a new state
REEOT_HOOK(HandleMessage, function::eot_BaseHeroSM_HandleMessage, void,
           (uint32_t address, uint32_t message)) {
  constexpr uint32_t kTakeOver = 0x47A11FBB;
  const Hero hero(address);
  original.Continue();
  if (message != kTakeOver) {
    return;
  }
  const hero::States states = hero.GetStates();
  if (states.current == hero::kHang && states.next == hero::kNoState) {
    ExitHang(hero);
  }
  EndChange(hero);
}

// For the enemies he is in the air
REEOT_HOOK(GetStateFlags, function::eot_BaseHeroSM_GetStateFlags, uint32_t,
           (uint32_t address, uint32_t state)) {
  constexpr uint32_t kInAir = 4;
  return state == hero::kHang ? kInAir : original.Continue();
}

// The game aims level, which misses all enemies below him
REEOT_HOOK(AimShot, function::eot_BaseHeroSM_UpdateAim, void, (uint32_t address)) {
  const Hero hero(address);
  original.Continue();
  if (hero.GetStates().current == hero::kHang) {
    hero.AimWithCamera();
  }
}

// It has to be the one in his own table. The game looks there to find out when a shot is over
REEOT_HOOK(GetShotAnimation, function::eot_HeroWebShot_GetAnimation, uint32_t, (uint32_t shooter)) {
  const Hero hero = Hero::GetShooting(shooter);
  const uint32_t shot = hero.GetStates().current == hero::kHang ? hero.GetSwingShot() : 0;
  return shot != 0 ? shot : original.Continue();
}

// A hero who hangs would stay in a state without code, so the hooks stay and he lets go
REEOT_ON(kReeotEventEnabled) {
  SetOn(number != 0);
}

REEOT_START() {
  reeot_keep_hooks();
  hang_poses::Load();
}

}  // namespace web_hang
