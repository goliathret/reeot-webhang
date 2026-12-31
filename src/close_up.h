#pragma once

#include "hang.h"

namespace web_hang {

void SetCloseUp(const Hero& hero, Hang& hang, bool is_on);

// The camera comes near when he hangs calmly, as the game does it when he stands still
void UpdateCloseUp(const Hero& hero, Hang& hang, float speed, float seconds);

}  // namespace web_hang
