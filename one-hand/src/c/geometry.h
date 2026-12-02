/* One Hand geometry.
 *
 * Pure integer maths, no Pebble headers, so test/test_geometry.c compiles
 * exactly what the watch runs.
 *
 * A round dial carries one hand, the minute hand. A window at its tip shows
 * the minute; a window at the centre shows the hour. Every length is a share
 * of the dial radius, so the 1-bit screens and the big colour screens get the
 * same face.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "variant.h"

typedef struct {
  int16_t x, y, w, h;
} OhRect;

typedef struct {
  int16_t screen_w, screen_h;

  int16_t cx, cy; /* dial centre */
  int16_t r;      /* ring radius */

  int16_t tick_outer;    /* markers start this far out */
  int16_t hour_len;      /* a regular hour marker */
  int16_t hour_long_len; /* 12, 3, 6 and 9 */
  int16_t hour_w;
  int16_t min_len;      /* a minute marker */
  int16_t min_long_len; /* every fifth */
  int16_t min_w;

  int16_t tip_d; /* tip window diameter */
  int16_t tip_c; /* tip window centre, from the dial centre */

  int16_t hub_d; /* centre window diameter */
  int16_t dot_d; /* pivot dot when there is no centre window */

  int16_t hand_w;
} OhMetrics;

static inline int16_t oh_scale(int16_t v, int16_t r) {
  return (int16_t)(((int32_t)v * r + 41) / 83);
}

static inline OhMetrics oh_metrics(int16_t screen_w, int16_t screen_h,
                                   OhRect vis) {
  OhMetrics m = {0};
  m.screen_w = screen_w;
  m.screen_h = screen_h;

  /* The dial is a circle, so the shorter side of the visible area owns it. */
  int16_t side = vis.w < vis.h ? vis.w : vis.h;
  if (side < 60) side = 60;

  const int16_t margin = (int16_t)((side * 4 + 50) / 100); /* ~4% of the glass */
  m.r = (int16_t)(side / 2 - margin);
  m.cx = (int16_t)(vis.x + vis.w / 2);
  m.cy = (int16_t)(vis.y + vis.h / 2);

  m.tick_outer = (int16_t)(m.r - oh_scale(5, m.r));
  m.hour_len = oh_scale(6, m.r);
  m.hour_long_len = oh_scale(9, m.r);
  m.hour_w = oh_scale(2, m.r);
  if (m.hour_w < 2) m.hour_w = 2;
  m.min_len = oh_scale(4, m.r);
  m.min_long_len = oh_scale(7, m.r);
  m.min_w = 1;

  /* The tip window is the hand's head; the centre window is smaller so the
   * hand still shows between them and the minute reads first. */
  m.tip_d = (int16_t)((m.r * OH_TIP_PCT / 100) & ~1);
  if (m.tip_d < 22) m.tip_d = 22;
  m.tip_c = (int16_t)(m.r - m.tip_d / 2 - oh_scale(6, m.r));
  m.hub_d = (int16_t)((m.tip_d * OH_HUB_PCT / 100) & ~1);
  if (m.hub_d < 24) m.hub_d = 24;
  m.dot_d = oh_scale(8, m.r);
  if (m.dot_d < 6) m.dot_d = 6;

  m.hand_w = oh_scale(5, m.r);
  if (m.hand_w < 3) m.hand_w = 3;

  return m;
}
