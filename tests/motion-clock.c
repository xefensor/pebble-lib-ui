#include "motion-clock.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  XoceUiMotionClock layout = {.sampled = 10000000u};
  XoceUiMotionClock slide = {.sampled = 10000033u};
  assert(xoce_ui_motion_advance(&layout, 10000033u, 33u, 300u) == 33u);
  assert(xoce_ui_motion_advance(&layout, 10000075u, 33u, 300u) == 75u);
  assert(xoce_ui_motion_advance(&slide, 10000075u, 33u, 144u) == 42u);
  /* Both simultaneous transitions rebaseline after a jump, independently. */
  assert(xoce_ui_motion_advance(&layout, 13600075u, 33u, 300u) == 108u);
  assert(xoce_ui_motion_advance(&slide, 13600075u, 33u, 144u) == 75u);
  assert(xoce_ui_motion_advance(&layout, 10000075u, 33u, 300u) == 141u);
  assert(xoce_ui_motion_advance(&slide, 10000075u, 33u, 144u) == 108u);
  assert(xoce_ui_motion_advance(&slide, 10000075u, 33u, 144u) == 141u);
  assert(xoce_ui_motion_advance(&slide, 10000108u, 33u, 144u) == 144u);
  assert(xoce_ui_motion_advance(&slide, 10000141u, 33u, 144u) == 144u);

  XoceUiMotionClock wrap = {.sampled = UINT32_MAX - 5u};
  assert(xoce_ui_motion_advance(&wrap, 18u, 16u, 1000u) == 24u);
  assert(xoce_ui_motion_advance(&wrap, 518u, 16u, 1000u) == 524u);
  assert(xoce_ui_motion_advance(&wrap, 1019u, 16u, 1000u) == 540u);
  assert(xoce_ui_motion_advance(&wrap, 1034u, 16u, 1000u) == 556u);
  assert(xoce_ui_motion_advance(&wrap, 1050u, 16u, 0u) == 0u);
  XoceUiMotionClock large = {.sampled = 100u, .elapsed = UINT32_MAX - 1u};
  assert(xoce_ui_motion_advance(&large, 133u, 33u, UINT32_MAX) == UINT32_MAX);
  puts("Shared motion clock: frame bounds, clock jumps, wrap and independent saturation passed");
}
