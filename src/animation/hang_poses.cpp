#include "hang_poses.h"

namespace hang_poses {

namespace {

using reeot::Animation;
using reeot::Array;
using reeot::At;
using reeot::BigU32;

constexpr const char* kPackage = "reeot_webhang.pkz";

constexpr const char* kPoseNames[] = {
    "WebHang_In",
    "WebHang_Loop",
    "WebHang_Out",
};

struct Shot {
  const char* name;
  uint32_t usual;  // CRC of the name
  Animation animation;
};

Array<Animation, kPoseCount> poses;
Array<Shot, 2> shots = {{
    {"WebHang_Shot_Amazing", 0xCF8C8C59, {}},
    {"WebHang_Shot_2099", 0xC79371E3, {}},
}};
bool are_ready = false;

constexpr uint32_t kHandles = 0x82501B2C;
constexpr uint32_t kHandleLimit = 0x6000;
constexpr uint32_t kResourceName = 4;

// The CRC of what a handle of the game stands for, or 0
uint32_t GetName(uint32_t handle) {
  if ((handle >> 16) >= kHandleLimit) {
    return 0;
  }
  const uint32_t place = kHandles + (handle >> 16) * 8;
  const uint32_t resource = At<BigU32>(place + 4);
  if (At<BigU32>(place) != (handle & 0xFFFF) || resource == 0) {
    return 0;
  }
  return At<BigU32>(resource + kResourceName);
}

}  // namespace

bool Load() {
  are_ready = true;
  for (int pose = 0; pose < kPoseCount; ++pose) {
    are_ready &= poses[pose].Load(kPackage, kPoseNames[pose]);
  }
  for (Shot& shot : shots) {
    are_ready &= shot.animation.Load(kPackage, shot.name);
  }
  return are_ready;
}

uint32_t GetPose(Pose pose) {
  return are_ready ? poses[pose].GetHandle() : kReeotNoAnimation;
}

uint32_t GetShot(uint32_t usual) {
  const uint32_t name = GetName(usual);
  for (const Shot& shot : shots) {
    if (are_ready && shot.usual == name) {
      return shot.animation.GetHandle();
    }
  }
  return kReeotNoAnimation;
}

}  // namespace hang_poses
