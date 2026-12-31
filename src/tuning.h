// The feel of it, in metres and seconds

#pragma once

namespace web_hang {

constexpr float kWebLength = 80.0f;
constexpr float kLeastLength = 3.0f;
constexpr float kRoom = 1.0f;       // between him and the ground
constexpr float kReach = 0.5f;      // so far below the top he can get onto the ceiling
constexpr float kSlack = 1.0f;      // how far the web goes on when something holds him back
constexpr float kWebPull = 12.0f;   // speed at which the web corrects its length
constexpr float kWebShare = 0.25f;  // of the error in a step, more makes him shake
constexpr float kReelForce = 40.0f;
constexpr float kLost = 6.0f;  // further off than this, something else has moved him
constexpr float kLongestStep = 0.1f;

constexpr float kGravity = 16.0f;  // less than in a fall, for a slow pendulum
constexpr double kFallGravity = -35.0;
constexpr float kPush = 1.2f;  // of the stick, for each metre a second of the top speed
constexpr float kDragSteered = 0.25f;
constexpr float kDragFree = 1.6f;
constexpr float kFastRamp = 3.0f;
constexpr float kHighest = 0.2f;  // how level the web can get

constexpr float kTurnSpeed = 5.0f;
constexpr float kLeastSpeedToTurn = 1.5f;
constexpr float kShotTime = 0.4f;  // so long a shot turns him to the enemy

// The speed for a hang is clearly lower than the one for a web swing, or he would go back and forth
constexpr float kSwingShare = 0.95f;
constexpr float kShortSwing = 0.7f;
constexpr float kRelaxShare = 0.5f;
constexpr float kLeastSwing = 4.5f;  // length of a web that is enough for a web swing
constexpr float kSteepWeb = 0.7f;

// He is calm when he has been this slow for a while. The camera stays until he is clearly faster
constexpr float kCalmSpeed = 1.0f;
constexpr float kCalmTime = 1.5f;
constexpr float kRestlessSpeed = 2.0f;

constexpr float kLevelCeiling = -0.94f;  // to drop from
constexpr float kFlat = -0.9f;           // to climb onto
constexpr float kDropRoom = 6.0f;
constexpr float kUpright = 0.7f;

}  // namespace web_hang
