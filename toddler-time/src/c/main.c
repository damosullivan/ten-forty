/* Toddler Time: the hour big, the minutes as a fraction.
 *
 * Five stages round the time to a landmark. The big number is the hour you
 * say; the small mark is how far from it, above for "to" and below for
 * "past". Stages 1-2 keep the clock hour for "past" and draw elapsed pies
 * that never exceed half; stage 2's :45 and stages 3-5 name the next hour;
 * stages 3-5 write the fraction. Redrawn once a minute; no animation.
 */
#include <pebble.h>
#include <stdlib.h>

#include "stage.h"
#include "geometry.h"
#include "variant.h"

/* Bundled Roboto Bold, one size per screen. The font is digits only, so the
 * resource stays small; the layout scales with the hour. */
#if defined(PBL_PLATFORM_CHALK)
#define TT_BIG_PX 72
#define TT_BIG_FONT RESOURCE_ID_FONT_HOUR_72
#define TT_SMALL_FONT RESOURCE_ID_FONT_SMALL_29
#elif defined(PBL_PLATFORM_EMERY)
#define TT_BIG_PX 88
#define TT_BIG_FONT RESOURCE_ID_FONT_HOUR_88
#define TT_SMALL_FONT RESOURCE_ID_FONT_SMALL_35
#elif defined(PBL_PLATFORM_GABBRO)
#define TT_BIG_PX 100
#define TT_BIG_FONT RESOURCE_ID_FONT_HOUR_100
#define TT_SMALL_FONT RESOURCE_ID_FONT_SMALL_40
#else
#define TT_BIG_PX 63
#define TT_BIG_FONT RESOURCE_ID_FONT_HOUR_63
#define TT_SMALL_FONT RESOURCE_ID_FONT_SMALL_25
#endif

#define STAGE_KEY 1

/* Double tap within this window opens the quiz. A single tap while the quiz
 * is showing dismisses it; the timeout is the safety net. */
#define DOUBLE_TAP_MS 400
#define QUIZ_TIMEOUT_MS 45000

static Window *s_window;
static Layer *s_canvas;

static GFont s_big_font;
static GFont s_small_font;
static TtMetrics s_metrics;

static TtStage s_stage;
static int s_hour;
static int s_minute;
static TtReading s_reading;
static char s_hour_text[4];

/* Quiz mode: a random reading at the current stage, in the same grammar. */
static bool s_quiz;
static TtReading s_quiz_reading;
static char s_quiz_hour_text[4];
static AppTimer *s_quiz_timer;

/* Double-tap detector. The tap service reports one event per knock. */
static int s_tap_count;
static AppTimer *s_tap_timer;

/* ------------------------------------------------------------------ maths */

static int32_t div_round_local(int32_t n, int32_t d) {
  return n >= 0 ? (n + d / 2) / d : -((-n + d / 2) / d);
}

/* Angle 0 is 12 o'clock and turns clockwise. */
static GPoint polar(GPoint centre, int16_t radius, int32_t angle) {
  angle %= TRIG_MAX_ANGLE;
  if (angle < 0) angle += TRIG_MAX_ANGLE;
  return (GPoint){
      .x = (int16_t)(centre.x + div_round_local(
                                      (int32_t)sin_lookup(angle) * radius,
                                      TRIG_MAX_RATIO + 1)),
      .y = (int16_t)(centre.y - div_round_local(
                                      (int32_t)cos_lookup(angle) * radius,
                                      TRIG_MAX_RATIO + 1)),
  };
}

/* graphics_draw_circle leaves gaps at 1-bit, so the ring is short chords. */
static void draw_ring(GContext *ctx, GPoint centre, int16_t radius) {
  const int16_t segments = 120;
  GPoint prev = GPoint(centre.x, (int16_t)(centre.y - radius));
  for (int16_t i = 1; i <= segments; i++) {
    const int32_t a = (int32_t)(i % segments) * TRIG_MAX_ANGLE / segments;
    const GPoint p = polar(centre, radius, a);
    graphics_draw_line(ctx, prev, p);
    prev = p;
  }
}

/* A ringed pie. The filled sector starts at 12 and sweeps clockwise for
 * "past"; for "to" it ends at 12, so the wedge sits on the side the minutes
 * are on. */
static void draw_pie(GContext *ctx, int16_t cx, int16_t cy, int16_t diameter,
                     int num, int den, bool to, GColor ink) {
  const GPoint centre = GPoint(cx, cy);
  const int16_t radius = (int16_t)(diameter / 2);
  graphics_context_set_stroke_color(ctx, ink);
  graphics_context_set_fill_color(ctx, ink);
  draw_ring(ctx, centre, radius);

  const int32_t span = (int32_t)TRIG_MAX_ANGLE * num / den;
  const int32_t start = to ? TRIG_MAX_ANGLE - span : 0;
  const int32_t end = to ? TRIG_MAX_ANGLE : span;
  const int32_t step = TRIG_MAX_ANGLE / 360; /* one degree */
  for (int32_t a = start; a <= end; a += step) {
    graphics_draw_line(ctx, centre, polar(centre, radius, a));
  }
}

/* ------------------------------------------------------------------- text */

static GSize content_size(const char *text, GFont font) {
  const GRect probe = GRect(0, 0, 300, 200);
  return graphics_text_layout_get_content_size(
      text, font, probe, GTextOverflowModeFill, GTextAlignmentCenter);
}

/* Draw text so the ink's centre lands on (cx, ink_cy), not the line box's. */
static void draw_ink(GContext *ctx, const char *text, GFont font, int16_t cx,
                     int16_t ink_cy, int16_t lift) {
  const GSize sz = content_size(text, font);
  const GRect box = GRect((int16_t)(cx - sz.w / 2),
                          (int16_t)(ink_cy - sz.h / 2 - lift), sz.w, sz.h);
  graphics_draw_text(ctx, text, font, box, GTextOverflowModeFill,
                     GTextAlignmentCenter, NULL);
}

static void draw_big(GContext *ctx, const TtLayout *l,
                     const char *hour_text, GColor ink) {
  graphics_context_set_text_color(ctx, ink);
  draw_ink(ctx, hour_text, s_big_font, l->cx, l->hour_cy,
           tt_lift(s_metrics.big_px));
}

static void draw_small(GContext *ctx, const TtLayout *l,
                       const TtReading *reading, GColor ink) {
  graphics_context_set_text_color(ctx, ink);
  graphics_context_set_fill_color(ctx, ink);

  switch (reading->symbol) {
    case TT_PIE:
      draw_pie(ctx, l->cx, l->small_cy, s_metrics.pie_d, reading->num,
               reading->den, reading->side == TT_SIDE_ABOVE, ink);
      break;

    case TT_STACK: {
      char num[4];
      char den[4];
      snprintf(num, sizeof(num), "%d", reading->num);
      snprintf(den, sizeof(den), "%d", reading->den);
      const int16_t lift = tt_lift(s_metrics.small_px);
      draw_ink(ctx, num, s_small_font, l->cx,
               tt_stack_num_cy(l->small_cy, s_metrics), lift);
      draw_ink(ctx, den, s_small_font, l->cx,
               tt_stack_den_cy(l->small_cy, s_metrics), lift);

      const GSize a = content_size(num, s_small_font);
      const GSize b = content_size(den, s_small_font);
      const int16_t w = (int16_t)((a.w > b.w ? a.w : b.w) + 4);
      const GRect bar =
          GRect((int16_t)(l->cx - w / 2),
                tt_stack_bar_y(l->small_cy, s_metrics), w, s_metrics.stack_bar);
      graphics_fill_rect(ctx, bar, 0, GCornerNone);
      break;
    }

    case TT_NUMBER: {
      char buf[4];
      snprintf(buf, sizeof(buf), "%d", reading->value);
      draw_ink(ctx, buf, s_small_font, l->cx, l->small_cy,
               tt_lift(s_metrics.small_px));
      break;
    }

    default:
      break;
  }
}

/* ----------------------------------------------------------------- drawing */

static TtRect visible_bounds(void) {
#if defined(_PBL_API_EXISTS_layer_get_unobstructed_bounds)
  const GRect g = layer_get_unobstructed_bounds(s_canvas);
  return (TtRect){g.origin.x, g.origin.y, g.size.w, g.size.h};
#else
  const GRect g = layer_get_bounds(s_canvas);
  return (TtRect){g.origin.x, g.origin.y, g.size.w, g.size.h};
#endif
}

static void canvas_update(Layer *layer, GContext *ctx) {
  const GRect bounds = layer_get_bounds(layer);
  graphics_context_set_antialiased(ctx, false);

  /* Quiz mode is the inverse face: no extra element, just ink and paper
   * swapped, so a glance cannot mistake the question for the time. */
  const GColor bg = s_quiz ? GColorBlack : GColorWhite;
  const GColor ink = s_quiz ? GColorWhite : GColorBlack;
  graphics_context_set_fill_color(ctx, bg);
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);
  graphics_context_set_text_color(ctx, ink);
  graphics_context_set_stroke_color(ctx, ink);
  graphics_context_set_fill_color(ctx, ink);

  const TtReading *reading = s_quiz ? &s_quiz_reading : &s_reading;
  const char *hour_text = s_quiz ? s_quiz_hour_text : s_hour_text;
  const TtLayout l = tt_layout(*reading, visible_bounds(), s_metrics);
  draw_big(ctx, &l, hour_text, ink);
  draw_small(ctx, &l, reading, ink);
}

/* -------------------------------------------------------------- lifecycle */

static void update_reading(void) {
  s_reading = tt_reading(s_hour, s_minute, s_stage);
  snprintf(s_hour_text, sizeof(s_hour_text), "%d", s_reading.hour);
}

static void update_time(struct tm *t) {
  s_hour = t->tm_hour;
  s_minute = t->tm_min;
  update_reading();
}

static void tick_handler(struct tm *t, TimeUnits units_changed) {
  (void)units_changed;
  update_time(t);
  layer_mark_dirty(s_canvas);
}

/* ---------------------------------------------------------------- quiz mode */

static void stop_quiz(void) {
  s_quiz = false;
  if (s_quiz_timer) {
    app_timer_cancel(s_quiz_timer);
    s_quiz_timer = NULL;
  }
  layer_mark_dirty(s_canvas);
}

static void quiz_timeout(void *data) {
  (void)data;
  s_quiz_timer = NULL;
  s_quiz = false;
  layer_mark_dirty(s_canvas);
}

static void start_quiz(void) {
  const int step = tt_step(s_stage);
  const int slots = 60 / step;
  TtReading r = s_reading;

  /* A landmark at the current stage, never the real reading itself. */
  for (int tries = 0; tries < 8; tries++) {
    const int hour = rand() % 24;
    const int minute = (rand() % slots) * step;
    r = tt_reading(hour, minute, s_stage);
    if (!tt_same_reading(&r, &s_reading)) break;
  }

  s_quiz_reading = r;
  snprintf(s_quiz_hour_text, sizeof(s_quiz_hour_text), "%d", r.hour);
  s_quiz = true;

  if (s_quiz_timer) app_timer_cancel(s_quiz_timer);
  s_quiz_timer = app_timer_register(QUIZ_TIMEOUT_MS, quiz_timeout, NULL);
  layer_mark_dirty(s_canvas);
}

/* The tap service is the accelerometer's low-power tap detector, not raw
 * sampling. It reports one event per physical knock: two within DOUBLE_TAP_MS
 * open the quiz. A single tap while it is showing dismisses it. */
static void tap_reset(void *data) {
  (void)data;
  s_tap_timer = NULL;
  s_tap_count = 0;
}

static void tap_handler(AccelAxisType axis, int32_t direction) {
  (void)axis;
  (void)direction;

  if (s_quiz) {
    stop_quiz();
    return;
  }

  s_tap_count++;
  if (s_tap_count == 1) {
    if (s_tap_timer) app_timer_cancel(s_tap_timer);
    s_tap_timer = app_timer_register(DOUBLE_TAP_MS, tap_reset, NULL);
  } else {
    if (s_tap_timer) {
      app_timer_cancel(s_tap_timer);
      s_tap_timer = NULL;
    }
    s_tap_count = 0;
    start_quiz();
  }
}

static TtStage load_stage(void) {
#if TT_STAGE_OVERRIDE >= 0
  return (TtStage)TT_STAGE_OVERRIDE;
#else
  int v = persist_exists(STAGE_KEY) ? persist_read_int(STAGE_KEY)
                                    : TT_STAGE_DEFAULT;
  if (v < 0 || v >= STAGE_COUNT) v = TT_STAGE_DEFAULT;
  return (TtStage)v;
#endif
}

static void inbox_received(DictionaryIterator *it, void *context) {
  (void)context;

  /* Dev key: 1 opens a quiz, 0 dismisses it. The phone never sends it; it is
   * how the emulator exercises the mode without a tap. */
  Tuple *test = dict_find(it, MESSAGE_KEY_Test);
  if (test) {
    if (test->value->int32) {
      start_quiz();
    } else {
      stop_quiz();
    }
    return;
  }

  Tuple *t = dict_find(it, MESSAGE_KEY_Stage);
  if (!t) return;

  int v = (int)t->value->int32;
  if (v < 0) v = 0;
  if (v >= STAGE_COUNT) v = STAGE_COUNT - 1;
  s_stage = (TtStage)v;
  persist_write_int(STAGE_KEY, v);
  update_reading();
  layer_mark_dirty(s_canvas);
}

static void inbox_dropped(AppMessageResult reason, void *context) {
  (void)reason;
  (void)context;
}

/* The watch owns the stage; tell the phone so the settings page opens on the
 * real value. Never send from the phone's ready handler. */
static void send_stage(void) {
  DictionaryIterator *it;
  if (app_message_outbox_begin(&it) != APP_MSG_OK) return;
  dict_write_int32(it, MESSAGE_KEY_Stage, (int32_t)s_stage);
  app_message_outbox_send();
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

  s_big_font = fonts_load_custom_font(resource_get_handle(TT_BIG_FONT));
  s_small_font = fonts_load_custom_font(resource_get_handle(TT_SMALL_FONT));
  s_metrics = tt_metrics(TT_BIG_PX);

  s_stage = load_stage();
  time_t now = time(NULL);
  srand((unsigned)now);
  update_time(localtime(&now));

  app_message_register_inbox_received(inbox_received);
  app_message_register_inbox_dropped(inbox_dropped);
  app_message_open(64, 64);
  send_stage();

#if defined(_PBL_API_EXISTS_unobstructed_area_service_subscribe)
  unobstructed_area_service_subscribe(
      (UnobstructedAreaHandlers){.change = unobstructed_change}, NULL);
#endif

  accel_tap_service_subscribe(tap_handler);
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  layer_mark_dirty(s_canvas);
}

static void window_unload(Window *window) {
  (void)window;
  tick_timer_service_unsubscribe();
  accel_tap_service_unsubscribe();
  if (s_tap_timer) app_timer_cancel(s_tap_timer);
  if (s_quiz_timer) app_timer_cancel(s_quiz_timer);
#if defined(_PBL_API_EXISTS_unobstructed_area_service_subscribe)
  unobstructed_area_service_unsubscribe();
#endif
  app_message_deregister_callbacks();
  fonts_unload_custom_font(s_big_font);
  fonts_unload_custom_font(s_small_font);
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
