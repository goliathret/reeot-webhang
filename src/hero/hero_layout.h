// Where things are in the memory of a hero

#pragma once

#include <reeot/reeot.hpp>

namespace hero::layout {

constexpr uint32_t kLayer = 19;  // 0 is the one with the states
constexpr uint32_t kSlots = 20;  // Pointer to the current state and the next one
constexpr uint32_t kPlayer = 36;
constexpr uint32_t kShooter = 60;          // The part that shoots webs at enemies
constexpr uint32_t kAnimations = 280;      // The part that plays animations
constexpr uint32_t kAnimationTable = 684;  // Pointer to the animations of all states
constexpr uint32_t kAim = 784;             // Direction of a shot
constexpr uint32_t kCrawlNormal = 868;     // Away from the wall that he crawls on
constexpr uint32_t kHandle = 1236;         // Of his object
constexpr uint32_t kInputMask = 1240;      // Which player's buttons he listens to
constexpr uint32_t kHandBone = 1972;       // Where the webs of the right hand begin

constexpr uint32_t kFallVelocity = 2292;
constexpr uint32_t kCameraEntries = 2348;   // Pointer to those that he puts into the list
constexpr uint32_t kPhysicContexts = 2368;  // Pointer to one number for each state
constexpr uint32_t kHangingContext = 2;     // A value of it: as in a swing
constexpr uint32_t kHeight = 2408;          // Above the ground
constexpr uint32_t kWalkMode = 8580;
constexpr uint32_t kWalkNormal = 4;  // A value of it: nothing special
constexpr uint32_t kTurn = 8588;     // The part that turns him to a direction, step by step
constexpr uint32_t kTurnSpeedFront = kTurn + 132;
constexpr uint32_t kTurnSpeedUp = kTurn + 136;

constexpr uint32_t kSwingWeb = 10020;
constexpr uint32_t kWeb = 10024;  // The game cleans it up when the hero goes

constexpr uint32_t kSwingLength = 9296;  // Without the hand, see kHandHeight
constexpr uint32_t kSwingPivot = 9328;   // What the physics use
constexpr uint32_t kSwingAnchor = 9340;  // What the pose uses, the same place
constexpr uint32_t kSwingTarget = 9464;
constexpr uint32_t kSwingObject = 9476;  // What the web holds on to
constexpr uint32_t kSwingPhase = 9552;
constexpr uint32_t kSwingBlend = 9556;
constexpr uint32_t kSwingTargetWay = 9560;
constexpr uint32_t kSwingFrom = 9572;
constexpr uint32_t kSwingFlags = 14468;
constexpr uint8_t kHasSwingPhysics = 1;
constexpr uint32_t kSwingMarks = 14470;
constexpr uint8_t kIsSwingSlow = 2;
constexpr uint8_t kIsLeftHand = 0x20;  // This one holds the web
constexpr float kHandHeight = 2.1f;    // Of the hand that holds it, as the game counts

constexpr uint32_t kShooterHero = 36;
constexpr uint32_t kShooterKind = 40;  // 2 and 3 are special shots
constexpr uint32_t kSwingShots = 72;   // Animations, one for each hand that holds the web

constexpr uint32_t kShotAttack = 10344;  // Which shot comes next
constexpr uint32_t kPlainShot = 75;      // A value of it. The stronger ones follow
constexpr uint32_t kAttackHeld = 10588;  // How long each of ten buttons is held
constexpr uint32_t kAttackHeldSize = 40;
constexpr uint32_t kAttackPresses = 13444;  // Presses that no attack has used yet
constexpr uint32_t kAttackPressesSize = 12;

constexpr uint32_t kIsStunned = 13812;
constexpr uint32_t kIsFrozen = 14436;
constexpr uint32_t kJumpFlags = 14454;
constexpr uint8_t kCanDoubleJump = 4;
constexpr uint32_t kPhysicFlags = 14455;
constexpr uint8_t kPhysicForces = 0xA0;
constexpr uint32_t kDeathFlags = 14462;
constexpr uint8_t kIsDying = 0x80;
constexpr uint32_t kNodeFlags = 14463;
constexpr uint8_t kIsHeldByNode = 0x10;  // By a part of the level, such as a machine
constexpr uint32_t kExternalControl = 14464;
constexpr uint32_t kAutopilotFlags = 14510;
constexpr uint8_t kIsOnAutopilot = 0x40;

constexpr uint32_t kHangAnimation = 0xC8;  // In the table of animations: begin, hang, end
constexpr uint32_t kAnimationSet = 0xE754006A;
constexpr uint32_t kTellsEnd = 0x10;  // The state machine hears when it is over
constexpr double kBlendTime = 0.15;   // Seconds from the pose before

constexpr uint32_t kSwingAbility = 0x883D8798;  // Whether swinging is allowed
constexpr uint32_t kAbilityLock = 0x883CA104;
constexpr uint32_t kPlayedHero = 0x883C2268;
constexpr uint32_t kCameras = 0x883EBD74;  // The camera manager of each player
constexpr uint32_t kCameraSize = 204;
constexpr uint32_t kCameraMask = 64;    // What the stick for looking listens to
constexpr uint32_t kStandingStill = 4;  // The camera that comes near then

constexpr uint32_t kAbilityCrawl = 31;
constexpr uint32_t kAbilityStrongShot = 36;
constexpr uint32_t kAbilityStrongestShot = 37;
constexpr uint32_t kSurfaceFloor = 0x00400000;
constexpr uint32_t kCrawlOnFloor = 2;

}  // namespace hero::layout
