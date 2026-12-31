// Into the hang and out of it

#pragma once

#include "hang.h"

namespace web_hang {

bool TryHang(const Hero& hero);  // from the air
void TryDrop(const Hero& hero);  // from a ceiling, where the game first turns him over
void UpdateDrop(const Hero& hero);
bool TryRelax(const Hero& hero);  // from a web swing that got slow, on the same web

bool TrySwing(const Hero& hero, Hang& hang, float speed);  // into a web swing, on the same web
bool TryCrawl(const Hero& hero, const Vector& place);      // onto the ceiling

// Lets a web go that waits for a hang or a web swing which does not come any more
void EndChange(const Hero& hero);

}  // namespace web_hang
