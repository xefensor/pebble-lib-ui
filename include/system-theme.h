#pragma once

#include <pebble.h>
#include <pebble_sdk_version.h>

/* System appearance is independent of Quiet Time and of the last explicitly
 * selected palette. The app supplies that palette as an old-firmware fallback.
 * Do not call revision 113 exports on older firmware, even if the build SDK
 * supports them. Confirmed on both stock color platforms starting at 4.48. */
typedef struct {
  bool supported;
  bool dark;
} XoceUiSystemTheme;

static inline bool xoce_ui_system_theme_dark(XoceUiSystemTheme state,
                                             bool follow, bool fallback) {
  return follow && state.supported ? state.dark : fallback;
}

static inline XoceUiSystemTheme xoce_ui_system_theme_read(void) {
#if PBL_API_EXISTS(dark_mode_service_peek)
  const WatchInfoVersion v = watch_info_get_firmware_version();
  if (v.major > 4 || (v.major == 4 && v.minor >= 48))
    return (XoceUiSystemTheme){true, dark_mode_service_peek()};
#endif
  return (XoceUiSystemTheme){false, false};
}

static inline void xoce_ui_system_theme_subscribe(XoceUiSystemTheme state,
                                                  void (*handler)(bool)) {
#if PBL_API_EXISTS(dark_mode_service_subscribe)
  if (state.supported) dark_mode_service_subscribe(handler);
#else
  (void)state;
  (void)handler;
#endif
}

static inline void xoce_ui_system_theme_unsubscribe(XoceUiSystemTheme state) {
#if PBL_API_EXISTS(dark_mode_service_unsubscribe)
  if (state.supported) dark_mode_service_unsubscribe();
#else
  (void)state;
#endif
}
