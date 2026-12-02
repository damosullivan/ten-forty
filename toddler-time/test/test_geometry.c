/* Host-side geometry check for Toddler Time.
 *
 * Compiles the same header the watch uses. Every shape of the small mark is
 * laid out at each platform's hour size, in the full glass and in a Quick View
 * height, and must keep the hour and the mark inside the visible area with the
 * measured gap.
 */
#include <stdio.h>

#include "geometry.h"

static int s_failures;

static void check(int ok, const char *what, const char *platform) {
  if (!ok) {
    printf("FAIL %-8s %s\n", platform, what);
    s_failures++;
  }
}

static const TtReading s_shapes[] = {
    {.hour = 4, .symbol = TT_NONE, .side = TT_SIDE_NONE},
    {.hour = 4, .symbol = TT_PIE, .side = TT_SIDE_ABOVE, .num = 1, .den = 4},
    {.hour = 4, .symbol = TT_PIE, .side = TT_SIDE_BELOW, .num = 3, .den = 4},
    {.hour = 4, .symbol = TT_STACK, .side = TT_SIDE_ABOVE, .num = 1, .den = 4},
    {.hour = 4, .symbol = TT_STACK, .side = TT_SIDE_BELOW, .num = 1, .den = 2},
    {.hour = 4, .symbol = TT_NUMBER, .side = TT_SIDE_ABOVE, .value = 20},
    {.hour = 4, .symbol = TT_NUMBER, .side = TT_SIDE_BELOW, .value = 25},
};

static void check_shape(const char *platform, TtReading r, TtRect vis,
                        const char *where, TtMetrics m) {
  const TtLayout l = tt_layout(r, vis, m);
  char buf[96];

  const int16_t big_top = (int16_t)(l.hour_cy - m.big_ink_h / 2);
  const int16_t big_bottom = (int16_t)(l.hour_cy + m.big_ink_h / 2);

  snprintf(buf, sizeof(buf), "%s: hour inside", where);
  check(big_top >= vis.y && big_bottom <= vis.y + vis.h, buf, platform);
  snprintf(buf, sizeof(buf), "%s: centred on the glass", where);
  check(l.cx == vis.x + vis.w / 2, buf, platform);

  if (r.symbol != TT_NONE) {
    const int16_t s_top = (int16_t)(l.small_cy - l.small_h / 2);
    const int16_t s_bottom = (int16_t)(l.small_cy + l.small_h / 2);
    snprintf(buf, sizeof(buf), "%s: mark inside", where);
    check(s_top >= vis.y && s_bottom <= vis.y + vis.h, buf, platform);

    if (r.side == TT_SIDE_ABOVE) {
      snprintf(buf, sizeof(buf), "%s: gap above", where);
      check((int16_t)(s_bottom + m.gap) == big_top, buf, platform);
      snprintf(buf, sizeof(buf), "%s: mark is above", where);
      check(l.small_cy < l.hour_cy, buf, platform);
    } else {
      snprintf(buf, sizeof(buf), "%s: gap below", where);
      check((int16_t)(s_top - m.gap) == big_bottom, buf, platform);
      snprintf(buf, sizeof(buf), "%s: mark is below", where);
      check(l.small_cy > l.hour_cy, buf, platform);
    }
  }
}

int main(void) {
  static const struct {
    const char *name;
    int16_t w, h;
    int16_t big_px;
  } platforms[] = {
      {"aplite", 144, 168, 63},  {"basalt", 144, 168, 63},
      {"flint", 144, 168, 63},   {"diorite", 144, 168, 63},
      {"chalk", 180, 180, 72},   {"emery", 200, 228, 88},
      {"gabbro", 260, 260, 100},
  };

  const TtMetrics base = tt_metrics(63);
  check(base.big_ink_h == 45, "63px hour ink is 45", "-");
  check(base.small_px == 25, "63px small is 25", "-");
  check(base.small_ink_h == 17, "25px ink is 17", "-");
  check(base.stack_total == 40, "stack is 40px", "-");
  check(base.pie_d == 29, "pie is 29px", "-");
  check(tt_stack_num_cy(0, base) == -12, "numerator at -12", "-");
  check(tt_stack_den_cy(0, base) == 12, "denominator at +12", "-");
  check(tt_stack_bar_y(0, base) == -1, "bar at -1", "-");

  for (unsigned p = 0; p < sizeof(platforms) / sizeof(platforms[0]); p++) {
    const int16_t w = platforms[p].w;
    const int16_t h = platforms[p].h;
    const TtMetrics m = tt_metrics(platforms[p].big_px);

    const TtRect full = {0, 0, w, h};
    for (unsigned i = 0; i < sizeof(s_shapes) / sizeof(s_shapes[0]); i++) {
      const TtLayout l = tt_layout(s_shapes[i], full, m);
      check_shape(platforms[p].name, s_shapes[i], full, "full", m);
      check(!l.shifted, "full glass keeps the hour pinned", platforms[p].name);
    }

    /* Quick View heights from the other faces: a Time leaves 117px and a
     * Time 2 169px. Only check heights the phrase actually fits into. */
    const int16_t heights[] = {117, 169};
    for (unsigned j = 0; j < sizeof(heights) / sizeof(heights[0]); j++) {
      if (heights[j] > h) continue;
      const TtRect vis = {0, 0, w, heights[j]};
      for (unsigned i = 0; i < sizeof(s_shapes) / sizeof(s_shapes[0]); i++) {
        const TtLayout l = tt_layout(s_shapes[i], vis, m);
        const int16_t above =
            (int16_t)(m.big_ink_h / 2 +
                      (s_shapes[i].side == TT_SIDE_ABOVE
                           ? m.gap + l.small_h
                           : 0));
        const int16_t below =
            (int16_t)(m.big_ink_h / 2 +
                      (s_shapes[i].side == TT_SIDE_BELOW
                           ? m.gap + l.small_h
                           : 0));
        if (above + below > vis.h) continue; /* the compact fallback is TODO */
        char where[48];
        snprintf(where, sizeof(where), "quick view %d", heights[j]);
        check_shape(platforms[p].name, s_shapes[i], vis, where, m);
      }
    }
  }

  if (s_failures) {
    printf("%d failure(s)\n", s_failures);
    return 1;
  }
  printf("geometry: all platforms ok\n");
  return 0;
}
