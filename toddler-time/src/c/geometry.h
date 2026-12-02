/* Toddler Time geometry.
 *
 * Pure integer maths, no Pebble headers, so test/test_geometry.c compiles the
 * same layout the watch runs. The hour's ink is pinned to the centre of the
 * visible area; the small mark sits on the side it belongs. If Quick View
 * shortens the glass, the whole phrase recentres, which is the only time the
 * hour moves.
 *
 * Every length follows the hour's pixel height, so the same face holds on the
 * 144px screens and the 260px Gabbro. The bundled Roboto is built at 63, 76,
 * 88 and 114px; the fractions follow at 25, 30, 35 and 45px.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "stage.h"

typedef struct {
  int16_t x, y, w, h;
} TtRect;

typedef struct {
  int16_t big_px;
  int16_t big_ink_h;
  int16_t small_px;
  int16_t small_ink_h;
  int16_t stack_gap;
  int16_t stack_bar;
  int16_t stack_total;
  int16_t pie_d;
  int16_t gap;
} TtMetrics;

typedef struct {
  int16_t cx;       /* centre of the visible area */
  int16_t hour_cy;  /* ink centre of the big hour */
  int16_t small_cy; /* centre of the small element (0 when none) */
  int16_t vis_top;
  int16_t vis_bottom;
  int16_t small_h;
  bool shifted; /* true when Quick View had to recentre the phrase */
} TtLayout;

/* Measured from Roboto Bold: the ink is about 0.714em, the fraction about
 * 0.68 of its own size. The gaps and the pie keep the mockup's proportions. */
static inline TtMetrics tt_metrics(int16_t big_px) {
  TtMetrics m = {0};
  m.big_px = big_px;
  m.big_ink_h = (int16_t)((big_px * 714 + 500) / 1000);
  m.small_px = (int16_t)((big_px * 397 + 500) / 1000);
  if (m.small_px < 18) m.small_px = 18;
  m.small_ink_h = (int16_t)((m.small_px * 680 + 500) / 1000);
  m.stack_gap = (int16_t)((m.small_px + 6) / 12);
  if (m.stack_gap < 2) m.stack_gap = 2;
  m.stack_bar = (int16_t)((m.small_px + 6) / 12);
  if (m.stack_bar < 2) m.stack_bar = 2;
  m.stack_total =
      (int16_t)(m.small_ink_h * 2 + m.stack_gap * 2 + m.stack_bar);
  m.pie_d = (int16_t)((big_px * 46 + 50) / 100);
  m.gap = (int16_t)((big_px * 7 + 50) / 100);
  if (m.gap < 3) m.gap = 3;
  return m;
}

static inline int16_t tt_small_h(TtSymbol symbol, TtMetrics m) {
  switch (symbol) {
    case TT_PIE:
      return m.pie_d;
    case TT_STACK:
      return m.stack_total;
    case TT_NUMBER:
      return m.small_ink_h;
    default:
      return 0;
  }
}

static inline TtLayout tt_layout(TtReading r, TtRect vis, TtMetrics m) {
  TtLayout l = {0};
  l.cx = (int16_t)(vis.x + vis.w / 2);
  l.vis_top = vis.y;
  l.vis_bottom = (int16_t)(vis.y + vis.h);
  l.small_h = tt_small_h(r.symbol, m);

  const int16_t half = m.big_ink_h / 2;
  int16_t above = half;
  int16_t below = half;
  if (r.side == TT_SIDE_ABOVE) above = (int16_t)(half + m.gap + l.small_h);
  if (r.side == TT_SIDE_BELOW) below = (int16_t)(half + m.gap + l.small_h);

  const int16_t need = (int16_t)(above + below);
  const int16_t pinned = (int16_t)(vis.y + vis.h / 2);
  if (need <= vis.h && pinned - above >= vis.y &&
      pinned + below <= vis.y + vis.h) {
    l.hour_cy = pinned;
    l.shifted = false;
  } else {
    int16_t spare = (int16_t)(vis.h - need);
    if (spare < 0) spare = 0;
    l.hour_cy = (int16_t)(vis.y + above + spare / 2);
    l.shifted = true;
  }

  if (r.side == TT_SIDE_ABOVE) {
    l.small_cy = (int16_t)(l.hour_cy - half - m.gap - l.small_h / 2);
  } else if (r.side == TT_SIDE_BELOW) {
    l.small_cy = (int16_t)(l.hour_cy + half + m.gap + l.small_h / 2);
  } else {
    l.small_cy = 0;
  }
  return l;
}

/* The stacked fraction is a numerator, a bar and a denominator. The ink
 * centres are derived from the reserved stack box. */
static inline int16_t tt_stack_num_cy(int16_t small_cy, TtMetrics m) {
  return (int16_t)(small_cy - m.stack_total / 2 + m.small_ink_h / 2);
}

static inline int16_t tt_stack_den_cy(int16_t small_cy, TtMetrics m) {
  return (int16_t)(small_cy + m.stack_total / 2 - m.small_ink_h / 2);
}

static inline int16_t tt_stack_bar_y(int16_t small_cy, TtMetrics m) {
  return (int16_t)(small_cy - m.stack_bar / 2);
}

/* The text box is taller than the ink and the digits sit low in it. The lift
 * is measured from the emulator at each size, not derived. */
static inline int16_t tt_lift(int16_t px) {
  return (int16_t)((px * 15 + 50) / 100);
}
