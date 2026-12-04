/* Toddler Time: rounding and the reading grammar.
 *
 * Pure integer logic with no Pebble headers, so test/test_stage.c compiles
 * exactly what the watch runs. The face has five stages; each one floors the
 * minute to a landmark and turns the landmark into a small phrase:
 *
 *   big number  = the hour you say
 *   small mark  = how far from that hour
 *   above       = still to come ("to")
 *   below       = already gone ("past")
 *
 * The first two stages draw pies and never exceed half: "past" keeps the
 * clock hour with the elapsed pie below, and stage 2's :45 takes the spoken
 * form with a quarter pie above the next hour. From STAGE_QUARTER_SPOKEN the
 * hour becomes the one in the phrase and the fraction is written, so 3:45
 * reads "a quarter / 4". The offset is always 5, 10, 15, 20, 25 or 30, so the
 * face never shows a minute count above 30.
 */
#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef enum {
  STAGE_HALF = 0,
  STAGE_QUARTER,
  STAGE_QUARTER_SPOKEN,
  STAGE_TEN,
  STAGE_FIVE,
  STAGE_COUNT
} TtStage;

typedef enum {
  TT_NONE = 0,
  TT_PIE,    /* elapsed fraction, ringed disc */
  TT_STACK,  /* written fraction, numerator over denominator */
  TT_NUMBER, /* 5, 10, 20 or 25 */
} TtSymbol;

typedef enum {
  TT_SIDE_NONE = 0,
  TT_SIDE_ABOVE,
  TT_SIDE_BELOW,
} TtSide;

typedef struct {
  int hour;     /* 1..12, the hour named by the phrase */
  TtSymbol symbol;
  TtSide side;
  int num, den; /* TT_PIE and TT_STACK */
  int value;    /* TT_NUMBER */
  int landmark; /* the floored minute, 0..55 */
} TtReading;

static inline int tt_step(TtStage stage) {
  switch (stage) {
    case STAGE_HALF:
      return 30;
    case STAGE_QUARTER:
    case STAGE_QUARTER_SPOKEN:
      return 15;
    case STAGE_TEN:
      return 10;
    case STAGE_FIVE:
      return 5;
    default:
      return 30;
  }
}

static inline int tt_hour12(int hour24) {
  const int h = hour24 % 12;
  return h == 0 ? 12 : h;
}

static inline bool tt_spoken(TtStage stage) {
  return stage >= STAGE_QUARTER_SPOKEN;
}

static inline bool tt_same_reading(const TtReading *a, const TtReading *b) {
  return a->hour == b->hour && a->symbol == b->symbol &&
         a->side == b->side && a->num == b->num && a->den == b->den &&
         a->value == b->value;
}

static inline TtReading tt_reading(int hour24, int minute, TtStage stage) {
  TtReading r = {0};
  const int step = tt_step(stage);
  const int landmark = (minute / step) * step;
  r.landmark = landmark;
  r.hour = tt_hour12(hour24);

  if (landmark == 0) {
    r.symbol = TT_NONE;
    r.side = TT_SIDE_NONE;
    return r;
  }

  if (!tt_spoken(stage)) {
    /* The pie stages. "Past" keeps the clock hour and sweeps the elapsed
     * fraction clockwise from 12; stage 2's :45 instead names the next hour
     * with a quarter pie above it, so no pie ever exceeds half. */
    if (stage == STAGE_QUARTER && landmark == 45) {
      r.side = TT_SIDE_ABOVE;
      r.hour = tt_hour12(hour24 + 1);
      r.symbol = TT_PIE;
      r.num = 1;
      r.den = 4;
      return r;
    }
    r.side = TT_SIDE_BELOW;
    if (landmark == 15) {
      r.symbol = TT_PIE;
      r.num = 1;
      r.den = 4;
    } else if (landmark == 30) {
      r.symbol = TT_PIE;
      r.num = 1;
      r.den = 2;
    }
    return r;
  }

  int offset;
  if (landmark <= 30) {
    r.side = TT_SIDE_BELOW;
    offset = landmark;
  } else {
    r.side = TT_SIDE_ABOVE;
    offset = 60 - landmark;
    r.hour = tt_hour12(hour24 + 1);
  }

  if (offset == 15) {
    r.symbol = TT_STACK;
    r.num = 1;
    r.den = 4;
  } else if (offset == 30) {
    r.symbol = TT_STACK;
    r.num = 1;
    r.den = 2;
  } else {
    r.symbol = TT_NUMBER;
    r.value = offset;
  }
  return r;
}
