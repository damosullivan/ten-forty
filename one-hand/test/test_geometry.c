/* Host-side geometry check. Compiles the same header the watch uses, so the
 * scaling and Quick View rules are exercised for every platform without an
 * emulator. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "geometry.h"

typedef struct {
  const char *name;
  int16_t w, h;
} Platform;

static const Platform k_platforms[] = {
    {"aplite", 144, 168}, {"basalt", 144, 168}, {"flint", 144, 168},
    {"chalk", 180, 180},  {"diorite", 144, 168}, {"emery", 200, 228},
    {"gabbro", 260, 260},
};

static void check(int16_t w, int16_t h, int16_t vis_h, const char *name) {
  const OhRect vis = {0, (int16_t)((h - vis_h) / 2), w, vis_h};
  const OhMetrics m = oh_metrics(w, h, vis);

  /* The dial is a circle inside the visible area, with its margin. */
  assert(m.cx - m.r >= vis.x);
  assert(m.cx + m.r <= vis.x + vis.w);
  assert(m.cy - m.r >= vis.y);
  assert(m.cy + m.r <= vis.y + vis.h);

  /* The ring is inside the glass and the markers inside the ring. */
  assert(m.tick_outer < m.r);

  /* The tip window clears the ring and stays wholly on screen. */
  assert(m.tip_c + m.tip_d / 2 <= m.r - 1);
  assert(m.tip_d >= 22);
  assert(m.tip_c > m.tip_d / 2);

  /* The centre window fits inside the tip window's inner edge, so there is
   * always a visible piece of hand between the two. */
  assert(m.hub_d / 2 < m.tip_c - m.tip_d / 2);
  assert(m.hub_d >= 24);

  /* A hand at least 3px wide survives on the 1-bit screens. */
  assert(m.hand_w >= 3);

  printf("%-8s %3dx%-3d vis %3d  r %3d  tip %2d @ %3d  hub %2d  "
         "hand %d\n",
         name, w, h, vis_h, m.r, m.tip_d, m.tip_c, m.hub_d, m.hand_w);
}

int main(void) {
  for (size_t i = 0; i < sizeof(k_platforms) / sizeof(k_platforms[0]); i++) {
    const Platform *p = &k_platforms[i];
    check(p->w, p->h, p->h, p->name);

    /* Quick View takes the bottom of the screen on the rectangular watches;
     * chalk reports no obstruction. Check a short visible area as well. */
    if (p->h > p->w) {
      check(p->w, p->h, (int16_t)(p->w + 20), p->name);
      check(p->w, p->h, (int16_t)(p->h * 2 / 3), p->name);
    }
  }
  printf("geometry ok\n");
  return 0;
}
