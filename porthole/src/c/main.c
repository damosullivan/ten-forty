/* Porthole: the time as two round windows on a blank field.
 *
 * There is no dial. The hour rides an inner ellipse at the hour-hand angle and
 * the minute rides an outer ellipse at the minute-hand angle; each window is a
 * black aperture with its own number knocked out of it. Nothing else is drawn.
 * Redrawn once a minute; no animation.
 */
#include <pebble.h>

#include "geometry.h"

/* A window is a hole in the dial, not a disc on it. Solid reads better against
 * an empty screen; set to 0 for white discs with a 1px rim. */
#define WINDOW_SOLID 1

static Window *s_window;
static Layer *s_canvas;

static PhMetrics s_m;
static int s_hour;
static int s_minute;
static char s_hour_text[4];
static char s_min_text[4];

/* ------------------------------------------------------------------ maths */

static int32_t div_round(int32_t n, int32_t d) {
  return n >= 0 ? (n + d / 2) / d : -((-n + d / 2) / d);
}

/* A point on the ellipse. Angle 0 is 12 o'clock and turns clockwise. */
static GPoint orbit(int16_t rx, int16_t ry, int32_t angle) {
  return (GPoint){
      .x = (int16_t)(s_m.cx + div_round((int32_t)sin_lookup(angle) * rx,
                                        TRIG_MAX_RATIO + 1)),
      .y = (int16_t)(s_m.cy - div_round((int32_t)cos_lookup(angle) * ry,
                                        TRIG_MAX_RATIO + 1)),
  };
}

#if !WINDOW_SOLID
/* graphics_draw_circle leaves gaps at 1-bit, so circles are closed runs of
 * short chords. At 3 degrees a chord is under 1px at window size. */
static void draw_circle_chords(GContext *ctx, GPoint centre, int16_t radius) {
  const int16_t segments = 120;
  GPoint prev = (GPoint){centre.x, (int16_t)(centre.y - radius)};
  for (int16_t i = 1; i <= segments; i++) {
    const int32_t a = (int32_t)(i % segments) * TRIG_MAX_ANGLE / segments;
    const GPoint p = (GPoint){
        .x = (int16_t)(centre.x + div_round((int32_t)sin_lookup(a) * radius,
                                            TRIG_MAX_RATIO + 1)),
        .y = (int16_t)(centre.y - div_round((int32_t)cos_lookup(a) * radius,
                                            TRIG_MAX_RATIO + 1)),
    };
    graphics_draw_line(ctx, prev, p);
    prev = p;
  }
}
#endif

/* ----------------------------------------------------------------- windows */

static GFont window_font(void) {
  if (s_m.min_ap >= 40) return fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD);
  if (s_m.min_ap >= 30) return fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  return fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD);
}

/* The number is centred on the window, then lifted: the text box is taller
 * than the digits and the digits sit low in it. The lift is measured from the
 * emulator, not derived from the line height. */
static void draw_number(GContext *ctx, GPoint centre, const char *text) {
  GFont font = window_font();
  const GRect probe = GRect(0, 0, (int16_t)(s_m.min_ap * 2), 64);
  const GSize ink = graphics_text_layout_get_content_size(
      text, font, probe, GTextOverflowModeFill, GTextAlignmentCenter);
  const int16_t lift = s_m.min_ap >= 40 ? 4 : (s_m.min_ap >= 30 ? 3 : 2);
  const GRect box = GRect((int16_t)(centre.x - ink.w / 2),
                          (int16_t)(centre.y - ink.h / 2 - lift), ink.w,
                          ink.h);
  graphics_draw_text(ctx, text, font, box, GTextOverflowModeFill,
                     GTextAlignmentCenter, NULL);
}

static void draw_window(GContext *ctx, int16_t rx, int16_t ry, int32_t angle,
                        int16_t diameter, const char *text) {
  const GPoint c = orbit(rx, ry, angle);
  const int16_t radius = (int16_t)(diameter / 2);

#if WINDOW_SOLID
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_circle(ctx, c, radius);
  graphics_context_set_text_color(ctx, GColorWhite);
#else
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_circle(ctx, c, radius);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  draw_circle_chords(ctx, c, radius);
  graphics_context_set_text_color(ctx, GColorBlack);
#endif

  draw_number(ctx, c, text);
}

/* ----------------------------------------------------------------- drawing */

static PhRect visible_bounds(void) {
#if defined(_PBL_API_EXISTS_layer_get_unobstructed_bounds)
  const GRect g = layer_get_unobstructed_bounds(s_canvas);
  return (PhRect){g.origin.x, g.origin.y, g.size.w, g.size.h};
#else
  const GRect g = layer_get_bounds(s_canvas);
  return (PhRect){g.origin.x, g.origin.y, g.size.w, g.size.h};
#endif
}

static void canvas_update(Layer *layer, GContext *ctx) {
  const GRect bounds = layer_get_bounds(layer);
  graphics_context_set_antialiased(ctx, false);
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  s_m = ph_metrics(bounds.size.w, bounds.size.h, visible_bounds());
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_fill_color(ctx, GColorBlack);

  /* The hour window is drawn first, so the minute window always wins the
   * overlap near 12:00. The two reaches keep them apart; this is belt and
   * braces, and the minute is the thing you look at. */
  const int32_t hour_angle =
      (int32_t)(s_hour % 12) * (TRIG_MAX_ANGLE / 12) +
      (int32_t)s_minute * (TRIG_MAX_ANGLE / 720);
  const int32_t min_angle = (int32_t)s_minute * TRIG_MAX_ANGLE / 60;

  draw_window(ctx, s_m.hour_rx, s_m.hour_ry, hour_angle, s_m.hour_ap,
              s_hour_text);
  draw_window(ctx, s_m.min_rx, s_m.min_ry, min_angle, s_m.min_ap, s_min_text);
}

/* -------------------------------------------------------------- lifecycle */

static void update_time(struct tm *t) {
  s_hour = t->tm_hour;
  s_minute = t->tm_min;
  const int hour12 = s_hour % 12 == 0 ? 12 : s_hour % 12;
  snprintf(s_hour_text, sizeof(s_hour_text), "%d", hour12);
  snprintf(s_min_text, sizeof(s_min_text), "%02d", s_minute);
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
