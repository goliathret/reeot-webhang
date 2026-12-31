#include "close_up.h"

#include "settings.h"
#include "tuning.h"

namespace web_hang {

using reeot::engine::Action;

void SetCloseUp(const Hero& hero, Hang& hang, bool is_on) {
  if (is_on != hang.is_close) {
    hang.is_close = is_on;
    hero.SetCloseUp(is_on);
  }
}

void UpdateCloseUp(const Hero& hero, Hang& hang, float speed, float seconds) {
  const bool is_fighting = reeot::At<uint8_t>(0x883C9FCA) != 0;
  const Vector stick = hero.GetStick(kUp);
  const bool is_busy = is_fighting || Dot(stick, stick) > 0.0f || hero.IsHeld(Action::kSwing) ||
                       hang.reel != 0.0f || hang.shot > 0.0f || !hero.IsFree() ||
                       (!hang.is_close && hero.IsLookingAround());
  if (!settings::close_up.IsOn() || is_busy ||
      speed > (hang.is_close ? kRestlessSpeed : kCalmSpeed)) {
    hang.calm = 0.0f;
  } else {
    hang.calm += seconds;
  }
  SetCloseUp(hero, hang, hang.calm > (hang.is_close ? 0.0f : kCalmTime));
}

}  // namespace web_hang
