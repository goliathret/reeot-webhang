#pragma once

#include "hang.h"

namespace web_hang {

bool FindCeiling(const Vector& place, reeot::engine::Hit& hit);
bool IsHeld(const Hang& hang);  // the web can hold on to something that moves or breaks
bool IsCrawlCeiling(const reeot::engine::Hit& hit);

}  // namespace web_hang
