#include "ceiling.h"

#include "tuning.h"

namespace web_hang {

bool FindCeiling(const Vector& place, reeot::engine::Hit& hit) {
  return reeot::engine::Raycast(place + kUp, kUp * kWebLength, hit);
}

bool IsHeld(const Hang& hang) {
  reeot::engine::Hit hit;
  return hang.object == reeot::engine::kNoObject ||
         (reeot::engine::Raycast(hang.anchor - kUp * kReach, kUp * (2.0f * kReach), hit) &&
          hit.object == hang.object);
}

bool IsCrawlCeiling(const reeot::engine::Hit& hit) {
  constexpr uint32_t kCrawl = 0x00280000;
  constexpr uint32_t kNoCrawl = 0x20010000;
  return hit.object == reeot::engine::kNoObject && (hit.surface & kCrawl) != 0 &&
         (hit.surface & kNoCrawl) == 0 && hit.normal.y <= kFlat;
}

}  // namespace web_hang
