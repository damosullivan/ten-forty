/* Host-side geometry check for Porthole.
 *
 * Compiles the same header the watch uses, so the orbit, the window sizes and
 * the Quick View clamp are exercised for every platform without an emulator.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "geometry.h"

static int s_failures;

static void check(int ok, const char *what, const char *platform) {
  if (!ok) {
    printf("FAIL %-8s %s\n", platform, what);
    s_failures++;
  }
}

/* Every state the face can show: twelve hours by sixty minutes. Both hands'
 * angles are derived exactly as the watch derives them, so this walks the
 * actual poses rather than a superset. The closest is 12:00, when the two
 * angles meet and only the tracks keep the windows apart. */
static void check_no_overlap(const PhMetrics *m, const char *platform,
                             int16_t min_gap) {
  const int16_t radii = (int16_t)((m->min_ap + m->hour_ap) / 2);
  int16_t worst = 32767;
  int worst_hour = 0, worst_minute = 0;
  const double pi = 3.14159265358979323846;

  for (int hour = 0; hour < 12; hour++) {
    for (int minute = 0; minute < 60; minute++) {
      const double ha = ((double)hour * 30.0 + (double)minute * 0.5) * pi / 180.0;
      const double ma = (double)minute * 6.0 * pi / 180.0;
      const double hx = m->hour_rx * sin(ha), hy = m->hour_ry * cos(ha);
      const double mx = m->min_rx * sin(ma), my = m->min_ry * cos(ma);
      const int16_t gap = (int16_t)lround(hypot(mx - hx, my - hy)) - radii;
      if (gap < worst) {
        worst = gap;
        worst_hour = hour;
        worst_minute = minute;
      }
    }
  }
  if (worst < min_gap) {
    printf("FAIL %-8s windows come within %dpx at %02d:%02d (want >= %d)\n",
           platform, worst, worst_hour, worst_minute, min_gap);
    s_failures++;
  }
}

static void check_bubble_inside(const PhMetrics *m, PhRect vis,
                                const char *platform, const char *where) {
  const int32_t left = (int32_t)m->cx - m->min_rx - m->min_ap / 2;
  const int32_t right = (int32_t)m->cx + m->min_rx + m->min_ap / 2;
  const int32_t top = (int32_t)m->cy - m->min_ry - m->min_ap / 2;
  const int32_t bottom = (int32_t)m->cy + m->min_ry + m->min_ap / 2;

  char buf[96];
  snprintf(buf, sizeof(buf), "%s: minute window inside the glass", where);
  check(left >= vis.x && right <= vis.x + vis.w && top >= vis.y &&
            bottom <= vis.y + vis.h,
        buf, platform);

  const int32_t hleft = (int32_t)m->cx - m->hour_rx - m->hour_ap / 2;
  const int32_t hright = (int32_t)m->cx + m->hour_rx + m->hour_ap / 2;
  const int32_t htop = (int32_t)m->cy - m->hour_ry - m->hour_ap / 2;
  const int32_t hbottom = (int32_t)m->cy + m->hour_ry + m->hour_ap / 2;
  snprintf(buf, sizeof(buf), "%s: hour window inside the glass", where);
  check(hleft >= vis.x && hright <= vis.x + vis.w && htop >= vis.y &&
            hbottom <= vis.y + vis.h,
        buf, platform);
}

int main(void) {
  static const struct {
    const char *name;
    int16_t w, h;
  } platforms[] = {
      {"aplite", 144, 168},  {"basalt", 144, 168}, {"chalk", 180, 180},
      {"diorite", 144, 168}, {"emery", 200, 228},  {"flint", 144, 168},
      {"gabbro", 260, 260},
  };

  for (size_t p = 0; p < sizeof(platforms) / sizeof(platforms[0]); p++) {
    const int16_t w = platforms[p].w;
    const int16_t h = platforms[p].h;
    const PhRect full = {0, 0, w, h};
    const PhMetrics m = ph_metrics(w, h, full);

    check(m.min_ap % 2 == 0 && m.hour_ap % 2 == 0, "window sizes are even",
          platforms[p].name);
    check(m.min_ap > m.hour_ap, "the minute window is the larger one",
          platforms[p].name);
    check(m.min_rx > m.hour_rx && m.min_ry > m.hour_ry,
          "the minute rides outside the hour", platforms[p].name);
    check(m.min_ap >= 20, "the minute window is big enough for two digits",
          platforms[p].name);

    check_bubble_inside(&m, full, platforms[p].name, "full");
    check_no_overlap(&m, platforms[p].name, 2);

    /* Quick View, from a light obstruction to a severe one. Chalk reports
     * none; the others report heights between these. */
    const int16_t heights[] = {h - 20, 132, 122, 110, 96, 80, 60};
    for (size_t i = 0; i < sizeof(heights) / sizeof(heights[0]); i++) {
      if (heights[i] >= h || heights[i] < 60) continue;
      const PhRect vis = {0, 0, w, heights[i]};
      const PhMetrics q = ph_metrics(w, h, vis);
      check_bubble_inside(&q, vis, platforms[p].name, "quick view");
      check_no_overlap(&q, platforms[p].name, 1);
      check(q.min_ap <= m.min_ap, "quick view never grows a window",
            platforms[p].name);
      check(q.min_ap >= 14, "quick view keeps the window usable",
            platforms[p].name);
    }

    printf("%-8s %3dx%-3d dial  min %2dpx @ (%3d,%3d)  hour %2dpx @ (%3d,%3d)\n",
           platforms[p].name, w, h, m.min_ap, m.min_rx, m.min_ry, m.hour_ap,
           m.hour_rx, m.hour_ry);
  }

  if (s_failures) {
    printf("%d failure(s)\n", s_failures);
    return EXIT_FAILURE;
  }
  printf("geometry ok\n");
  return EXIT_SUCCESS;
}
