#pragma once

#include <stdint.h>

/* Presentation only. Start with the sampled wall-clock milliseconds and
 * elapsed=0. Advance on each relative timer callback, not on draw; the host
 * owns timer registration, cancellation and all real deadlines. */
typedef struct {
  uint32_t sampled;
  uint32_t elapsed;
} XoceUiMotionClock;

static inline uint32_t xoce_ui_motion_advance(XoceUiMotionClock *clock,
    uint32_t now, uint32_t frame_ms, uint32_t duration_ms) {
  /* Unsigned subtraction accepts ordinary uint32_t wrap. With a positive
   * frame interval, implausible deltas count as one frame. This keeps motion
   * progressing through backwards or large forwards wall-clock jumps. */
  const uint32_t interval = now - clock->sampled;
  clock->sampled = now;
  const uint32_t step = interval >= frame_ms && interval <= 500u ? interval : frame_ms;
  if (clock->elapsed >= duration_ms || step >= duration_ms - clock->elapsed)
    clock->elapsed = duration_ms;
  else
    clock->elapsed += step;
  return clock->elapsed;
}
