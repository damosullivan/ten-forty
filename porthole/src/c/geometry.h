/* Porthole geometry.
 *
 * Pure integer maths, no Pebble headers, so test/test_geometry.c compiles
 * exactly what the watch runs.
 *
 * There is no dial. The two windows ride an invisible ellipse that hugs the
 * glass: the hour window on an inner ellipse (the short hand's reach), the
 * minute window on an outer one (the long hand's reach). The different
 * reaches are what keep them apart at 12:00, when both angles meet.
 *
 * Quick View shortens the glass. The windows shrink with it, and the inner
 * reach is then clamped so the two can never touch, whatever the height.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
  int16_t x, y, w, h;
} PhRect;

typedef struct {
  int16_t screen_w, screen_h;

  int16_t cx, cy; /* centre of the ellipse */

  int16_t hour_rx, hour_ry; /* hour window centre orbit */
  int16_t min_rx, min_ry;   /* minute window centre orbit */

  int16_t hour_ap; /* hour window diameter */
  int16_t min_ap;  /* minute window diameter */
} PhMetrics;

static inline int16_t ph_scale(int16_t v, int16_t base) {
  return (int16_t)(((int32_t)v * base + 72) / 144);
}

static inline PhMetrics ph_metrics(int16_t screen_w, int16_t screen_h,
                                   PhRect vis) {
  PhMetrics m = {0};
  m.screen_w = screen_w;
  m.screen_h = screen_h;

  m.cx = (int16_t)(vis.x + vis.w / 2);
  m.cy = (int16_t)(vis.y + vis.h / 2);

  /* Reference: a 34px minute window on a 144x168 screen. It grows with the
   * screen, but stops at 46 where the type stops growing (Gothic 24). */
  int16_t ap = ph_scale(34, screen_w);
  if (ap > 46) ap = 46;

  /* Obstructed: keep the windows as large as the height allows. Solving
   * vis.h/2 - ap/2 - margin >= 0.92ap + gap + 6 for ap gives the cap below;
   * the 6 is the smallest useful inner reach, so the two windows still read as
   * a pair rather than a stack. */
  if (vis.h < screen_h) {
    const int16_t cap = (int16_t)(((int32_t)(vis.h - 22) * 100) / 284);
    if (ap > cap) ap = cap;
  }
  if (ap < 14) ap = 14;
  ap &= ~1;

  const int16_t margin = 3;
  const int16_t gap = 3;

  m.min_ap = ap;
  m.hour_ap = (int16_t)((ap * 84 / 100) & ~1);

  /* The window's edge sits `margin` inside the glass. */
  m.min_rx = (int16_t)(vis.w / 2 - ap / 2 - margin);
  m.min_ry = (int16_t)(vis.h / 2 - ap / 2 - margin);

  /* 45% of the outer reach: the short hand. Clamped so the two windows always
   * have `gap` between them along both axes, which also covers the one moment
   * they share a line: 12:00. */
  const int16_t clearance = (int16_t)((m.min_ap + m.hour_ap) / 2 + gap);
  int16_t hour_rx = (int16_t)(m.min_rx * 45 / 100);
  int16_t hour_ry = (int16_t)(m.min_ry * 45 / 100);
  if (hour_rx > m.min_rx - clearance) hour_rx = (int16_t)(m.min_rx - clearance);
  if (hour_ry > m.min_ry - clearance) hour_ry = (int16_t)(m.min_ry - clearance);
  if (hour_rx < 0) hour_rx = 0;
  if (hour_ry < 0) hour_ry = 0;

  m.hour_rx = hour_rx;
  m.hour_ry = hour_ry;

  return m;
}
