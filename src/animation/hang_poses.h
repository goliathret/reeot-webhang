#pragma once

#include <reeot/reeot.hpp>

namespace hang_poses {

enum Pose {
  kBegin,  // He turns over
  kHang,   // Repeats
  kEnd,    // He turns back
  kPoseCount
};

bool Load();

uint32_t GetPose(Pose pose);
uint32_t GetShot(uint32_t usual);  // By what the game plays in a web swing

}  // namespace hang_poses
