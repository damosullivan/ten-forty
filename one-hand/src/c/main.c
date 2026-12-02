/* One Hand: a minute hand, with the time carried in two windows.
 *
 * There is one hand on the dial. Its tip carries a round window with the
 * minute in it; a window at the centre carries the hour. Nothing else moves.
 * Redrawn once a minute; no animation.
 */
#include <pebble.h>

#include "geometry.h"
#include "variant.h"

static Window *s_window;
static Layer *s_canvas;

static OhMetrics s_m;
static int s_hour;
static int s_minute;
static char s_hour_text[4];
static char s_min_text[4];

/* ------------------------------------------------------------------ maths */

static int32_t div_round(int32_t n, int32_t d) {
  return n >= 0 ? (n + d / 2) / d : -((-n + d / 2) / d);
}

static GPoint polar(int16_t radius, int32_t angle) {
  return (GPoint){
      .x = (int16_t)(s_m.cx + div_round((int32_t)sin_lookup(angle) * radius,
                                        TRIG_MAX_RATIO + 1)),
      .y = (int16_t)(s_m.cy - div_round((int32_t)cos_lookup(angle) * radius,
                                        TRIG_MAX_RATIO + 1)),
  };
}

/* The ring is short chords, not graphics_draw_circle: with AA off the SDK
 * circle leaves gaps at 1-bit. */
static void draw_ring(GContext *ctx, int16_t radius) {
  const int16_t segments = 240;
  GPoint prev = polar(radius, 0);
  for (int16_t i = 1; i <= segments; i++) {
    const int32_t angle = (int32_t)(i % segments) * TRIG_MAX_ANGLE / segments;
    const GPoint p = polar(radius, angle);
    graphics_draw_line(ctx, prev, p);
    prev = p;
  }
}

/* A baton as a quad. gpath_draw_filled under-covers a 2px shape and parallel
 * lines stripe at diagonal angles, so the quad is filled scanline by scanline,
 * half-open at the bottom edge. */
static void fill_quad(GContext *ctx, const GPoint *p) {
  int16_t top = p[0].y;
  int16_t bottom = p[0].y;
  for (int i = 1; i < 4; i++) {
    if (p[i].y < top) top = p[i].y;
    if (p[i].y > bottom) bottom = p[i].y;
  }

  for (int16_t y = top; y <= bottom; y++) {
    int16_t x_min = 32767;
    int16_t x_max = -32768;
    for (int i = 0; i < 4; i++) {
      const GPoint a = p[i];
      const GPoint b = p[(i + 1) & 3];
      if (a.y == b.y) continue;
      const int16_t lo = a.y < b.y ? a.y : b.y;
      const int16_t hi = a.y < b.y ? b.y : a.y;
      if (y < lo || y >= hi) continue;
      const int16_t x =
          (int16_t)(a.x + (int32_t)(b.x - a.x) * (y - a.y) / (b.y - a.y));
      if (x < x_min) x_min = x;
      if (x > x_max) x_max = x;
    }
    if (x_min <= x_max) {
      graphics_draw_line(ctx, GPoint(x_min, y), GPoint(x_max, y));
    }
  }
}

static void baton_points(GPoint *p, int16_t inner, int16_t outer,
                         int16_t width, int32_t angle) {
  const int16_t cap = (int16_t)(width / 2);
  const GPoint a = polar((int16_t)(inner + cap), angle);
  const GPoint b = polar((int16_t)(outer - cap), angle);
  const int32_t sin = sin_lookup(angle);
  const int32_t cos = cos_lookup(angle);
  const int32_t off_x = div_round(cos * width * 8, TRIG_MAX_RATIO);
  const int32_t off_y = div_round(sin * width * 8, TRIG_MAX_RATIO);

  p[0] = GPoint((int16_t)(a.x - (off_x >> 4)), (int16_t)(a.y - (off_y >> 4)));
  p[1] = GPoint((int16_t)(a.x + (off_x >> 4)), (int16_t)(a.y + (off_y >> 4)));
  p[2] = GPoint((int16_t)(b.x + (off_x >> 4)), (int16_t)(b.y + (off_y >> 4)));
  p[3] = GPoint((int16_t)(b.x - (off_x >> 4)), (int16_t)(b.y - (off_y >> 4)));
}

static void draw_baton(GContext *ctx, int16_t inner, int16_t outer,
                       int16_t width, int32_t angle) {
  if (outer <= inner) return;
  GPoint p[4];
  baton_points(p, inner, outer, width, angle);
  fill_quad(ctx, p);
  if (width / 2 > 0) {
    graphics_fill_circle(ctx, polar(outer, angle), (int16_t)(width / 2));
    graphics_fill_circle(ctx, polar(inner, angle), (int16_t)(width / 2));
  }
}

/* A baton that narrows towards the tip. Four points, one quad; the caps are
 * hidden under the hub and tip windows, so it needs no rounding. */
static void draw_taper(GContext *ctx, int16_t inner, int16_t outer,
                       int16_t w_inner, int16_t w_outer, int32_t angle) {
  const GPoint a = polar(inner, angle);
  const GPoint b = polar(outer, angle);
  const int32_t sin = sin_lookup(angle);
  const int32_t cos = cos_lookup(angle);
  const int32_t ox_in = div_round(cos * w_inner * 8, TRIG_MAX_RATIO);
  const int32_t oy_in = div_round(sin * w_inner * 8, TRIG_MAX_RATIO);
  const int32_t ox_out = div_round(cos * w_outer * 8, TRIG_MAX_RATIO);
  const int32_t oy_out = div_round(sin * w_outer * 8, TRIG_MAX_RATIO);
  const GPoint p[4] = {
      GPoint((int16_t)(a.x - (ox_in >> 4)), (int16_t)(a.y - (oy_in >> 4))),
      GPoint((int16_t)(a.x + (ox_in >> 4)), (int16_t)(a.y + (oy_in >> 4))),
      GPoint((int16_t)(b.x + (ox_out >> 4)), (int16_t)(b.y + (oy_out >> 4))),
      GPoint((int16_t)(b.x - (ox_out >> 4)), (int16_t)(b.y - (oy_out >> 4))),
  };
  fill_quad(ctx, p);
}

/* The minute hand: from the centre to the tip window's centre. */
static void draw_hand(GContext *ctx, int32_t angle) {
#if OH_TAPER
  const int16_t w_in = (int16_t)(s_m.hand_w + 2);
  const int16_t w_out = (int16_t)(s_m.hand_w > 3 ? s_m.hand_w - 1 : 2);
  draw_taper(ctx, 0, s_m.tip_c, w_in, w_out, angle);
#else
  draw_baton(ctx, 0, s_m.tip_c, s_m.hand_w, angle);
#endif
}

/* ------------------------------------------------------------------- dial */

static void draw_markers(GContext *ctx) {
#if OH_MARKERS == 1
  for (int16_t i = 0; i < 12; i++) {
    const int32_t angle = (int32_t)i * (TRIG_MAX_ANGLE / 12);
    const bool long_tick = i % 3 == 0;
    const int16_t len = long_tick ? s_m.hour_long_len : s_m.hour_len;
    draw_baton(ctx, (int16_t)(s_m.tick_outer - len), s_m.tick_outer,
               s_m.hour_w, angle);
  }
#elif OH_MARKERS == 2
  for (int16_t i = 0; i < 60; i++) {
    const int32_t angle = (int32_t)i * (TRIG_MAX_ANGLE / 60);
    const bool long_tick = i % 5 == 0;
    const int16_t len = long_tick ? s_m.min_long_len : s_m.min_len;
    const GPoint inner =
        polar((int16_t)(s_m.tick_outer - len), angle);
    const GPoint outer = polar(s_m.tick_outer, angle);
    graphics_draw_line(ctx, inner, outer);
  }
#endif
}

/* ----------------------------------------------------------------- windows */

static GFont window_font(int16_t diameter) {
  if (diameter >= 52) return fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD);
  if (diameter >= 38) return fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  if (diameter >= 28) return fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  return fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD);
}

/* The number is centred on the window, then lifted: the text box is taller
 * than the digits and the digits sit low in it. The lift is measured from the
 * emulator, not derived from the line height. */
static void draw_number(GContext *ctx, GPoint centre, const char *text,
                        int16_t diameter) {
  GFont font = window_font(diameter);
  const GRect probe = GRect(0, 0, (int16_t)(diameter * 2), 64);
  const GSize ink = graphics_text_layout_get_content_size(
      text, font, probe, GTextOverflowModeFill, GTextAlignmentCenter);
  int16_t lift = 4;
  if (diameter >= 52) lift = 5;
  else if (diameter < 38) lift = 3;

  const GRect box = GRect((int16_t)(centre.x - ink.w / 2),
                          (int16_t)(centre.y - ink.h / 2 - lift), ink.w,
                          ink.h);
  graphics_draw_text(ctx, text, font, box, GTextOverflowModeFill,
                     GTextAlignmentCenter, NULL);
}

static void draw_window(GContext *ctx, GPoint centre, int16_t diameter,
                        const char *text) {
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_circle(ctx, centre, (int16_t)(diameter / 2));
  graphics_context_set_text_color(ctx, GColorWhite);
  draw_number(ctx, centre, text, diameter);
}

/* ----------------------------------------------------------------- drawing */

static OhRect visible_bounds(void) {
#if defined(_PBL_API_EXISTS_layer_get_unobstructed_bounds)
  const GRect g = layer_get_unobstructed_bounds(s_canvas);
  return (OhRect){g.origin.x, g.origin.y, g.size.w, g.size.h};
#else
  const GRect g = layer_get_bounds(s_canvas);
  return (OhRect){g.origin.x, g.origin.y, g.size.w, g.size.h};
#endif
}

static void canvas_update(Layer *layer, GContext *ctx) {
  const GRect bounds = layer_get_bounds(layer);
  graphics_context_set_antialiased(ctx, false);
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  s_m = oh_metrics(bounds.size.w, bounds.size.h, visible_bounds());
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_fill_color(ctx, GColorBlack);

  draw_ring(ctx, s_m.r);
  draw_markers(ctx);

  const int32_t min_angle = (int32_t)s_minute * TRIG_MAX_ANGLE / 60;
  draw_hand(ctx, min_angle);

  /* The windows go down after the hand, so the hand reads as passing behind
   * the apertures. The tip window is the minute reading in the shipped
   * variant; the centre one is the hour. */
#if OH_READING == 1
  draw_window(ctx, polar(s_m.tip_c, min_angle), s_m.tip_d, s_hour_text);
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_circle(ctx, GPoint(s_m.cx, s_m.cy), (int16_t)(s_m.dot_d / 2));
#else
#if OH_READING == 2
  draw_window(ctx, polar(s_m.tip_c, min_angle), s_m.tip_d, s_hour_text);
  draw_window(ctx, GPoint(s_m.cx, s_m.cy), s_m.hub_d, s_min_text);
#else
  draw_window(ctx, polar(s_m.tip_c, min_angle), s_m.tip_d, s_min_text);
  draw_window(ctx, GPoint(s_m.cx, s_m.cy), s_m.hub_d, s_hour_text);
#endif
#endif
}

/* -------------------------------------------------------------- lifecycle */

static void update_time(struct tm *t) {
  s_hour = t->tm_hour;
  s_minute = t->tm_min;
  const int hour12 = s_hour % 12 == 0 ? 12 : s_hour % 12;
  snprintf(s_hour_text, sizeof(s_hour_text), "%d", hour12);
#if OH_PAD_MINUTES
  snprintf(s_min_text, sizeof(s_min_text), "%02d", s_minute);
#else
  snprintf(s_min_text, sizeof(s_min_text), "%d", s_minute);
#endif
}

static void tick_handler(struct tm *t, TimeUnits units_changed) {
  (void)units_changed;
  update_time(t);
  layer_mark_dirty(s_canvas);
}

#if defined(_PBL_API_EXISTS_unobstructed_area_service_subscribe)
static void unobstructed_change(AnimationProgress progress, void *context) {
  (void)progress;
  (void)context;
  layer_mark_dirty(s_canvas);
}
#endif

static void window_load(Window *window) {
  const GRect bounds = layer_get_bounds(window_get_root_layer(window));
  s_canvas = layer_create(bounds);
  layer_set_update_proc(s_canvas, canvas_update);
  layer_add_child(window_get_root_layer(window), s_canvas);

  time_t now = time(NULL);
  update_time(localtime(&now));

#if defined(_PBL_API_EXISTS_unobstructed_area_service_subscribe)
  unobstructed_area_service_subscribe(
      (UnobstructedAreaHandlers){.change = unobstructed_change}, NULL);
#endif

  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  layer_mark_dirty(s_canvas);
}

static void window_unload(Window *window) {
  (void)window;
  tick_timer_service_unsubscribe();
#if defined(_PBL_API_EXISTS_unobstructed_area_service_subscribe)
  unobstructed_area_service_unsubscribe();
#endif

  layer_destroy(s_canvas);
}

int main(void) {
  s_window = window_create();
  window_set_background_color(s_window, GColorWhite);
  window_set_window_handlers(
      s_window, (WindowHandlers){.load = window_load, .unload = window_unload});
  window_stack_push(s_window, true);
  app_event_loop();
  window_destroy(s_window);
}
