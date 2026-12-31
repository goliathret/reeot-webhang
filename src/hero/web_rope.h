#pragma once

#include <reeot/reeot.hpp>

namespace hero {

struct WebEnd {
  uint8_t data[68];
};

struct WebData {
  WebEnd hand;   // Where it begins
  WebEnd point;  // Where it holds on
  uint8_t first[148];
  uint8_t marks;  // See kWebKeepsSpeed
  uint8_t second[11];
  reeot::BigF32 fade_time;  // Seconds, after it was released
  uint8_t third[20];
};
static_assert(sizeof(WebData) == 320 && offsetof(WebData, fade_time) == 296);

constexpr uint8_t kWebKeepsSpeed = 2;
constexpr float kWebFade = 0.7f;

constexpr reeot::Function<void(WebData* web)> kInitWeb{reeot::function::eot_WebRopeData_Init};
constexpr reeot::Function<void(WebEnd* end, uint32_t object, uint32_t bone, uint32_t, uint32_t)>
    kInitWebEndOnBone{reeot::function::eot_PositionHelper_InitObject};
constexpr reeot::Function<void(WebEnd* end, const reeot::BigVector* place)> kInitWebEndAtPoint{
    reeot::function::eot_PositionHelper_InitPoint};
constexpr reeot::Function<uint32_t(const WebData* web)> kCreateWeb{
    reeot::function::eot_WebRope_Create};
constexpr reeot::Function<void(uint32_t web)> kReleaseWeb{reeot::function::eot_WebRope_Kill};

}  // namespace hero
