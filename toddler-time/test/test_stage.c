/* Host-side check for the Toddler Time rounding and reading grammar.
 *
 * Walks every minute of every stage, then pins the handful of readings that
 * define the ladder.
 */
#include <stdio.h>

#include "stage.h"

static int s_failures;

static void check(int ok, const char *what) {
  if (!ok) {
    printf("FAIL %s\n", what);
    s_failures++;
  }
}

static void expect(const TtReading *r, int hour, TtSymbol symbol, TtSide side,
                   int num, int den, int value, const char *what) {
  char buf[160];
  const int ok = r->hour == hour && r->symbol == symbol && r->side == side &&
                 (symbol != TT_PIE && symbol != TT_STACK
                      ? 1
                      : (r->num == num && r->den == den)) &&
                 (symbol != TT_NUMBER ? 1 : r->value == value);
  if (!ok) {
    snprintf(buf, sizeof(buf),
             "%s: got hour=%d symbol=%d side=%d %d/%d value=%d", what, r->hour,
             r->symbol, r->side, r->num, r->den, r->value);
    check(0, buf);
  }
}

int main(void) {
  for (int s = 0; s < STAGE_COUNT; s++) {
    const int step = tt_step((TtStage)s);
    const int spoken = tt_spoken((TtStage)s);
    for (int h = 0; h < 24; h++) {
      for (int m = 0; m < 60; m++) {
        const TtReading r = tt_reading(h, m, (TtStage)s);
        char buf[160];

        if (r.landmark % step != 0 || r.landmark > m ||
            m - r.landmark >= step) {
          snprintf(buf, sizeof(buf), "floor stage %d %02d:%02d -> %d", s, h, m,
                   r.landmark);
          check(0, buf);
        }

        if (r.landmark == 0) {
          check(r.symbol == TT_NONE && r.side == TT_SIDE_NONE,
                "o'clock is bare");
        } else {
          check(r.symbol != TT_NONE, "a landmark has a mark");
        }

        if (r.side == TT_SIDE_ABOVE) {
          check(s >= STAGE_QUARTER, "quarters onward say 'to'");
          check(r.hour == tt_hour12(h + 1), "the 'to' hour comes next");
        } else {
          check(r.hour == tt_hour12(h), "the past hour is the clock hour");
        }

        if (r.symbol == TT_NUMBER) {
          check(spoken, "numbers only in the spoken stages");
          check(r.value == 5 || r.value == 10 || r.value == 20 ||
                    r.value == 25,
                "the offset is 5, 10, 20 or 25");
        }
        if (r.symbol == TT_STACK) {
          check(spoken, "written fractions only from stage 3");
          check(r.num == 1 && (r.den == 2 || r.den == 4),
                "a written fraction is 1/2 or 1/4");
        }
        if (r.symbol == TT_PIE) {
          check(!spoken, "pies only in the pie stages");
          check(r.num == 1 && (r.den == 2 || r.den == 4),
                "a pie is 1/4 or 1/2, never more");
        }
      }
    }
  }

  /* The four readings that define the ladder at the same real moment, 3:45. */
  TtReading r;
  r = tt_reading(3, 0, STAGE_HALF);
  expect(&r, 3, TT_NONE, TT_SIDE_NONE, 0, 0, 0, "stage 1 3:00");
  r = tt_reading(3, 30, STAGE_HALF);
  expect(&r, 3, TT_PIE, TT_SIDE_BELOW, 1, 2, 0, "stage 1 3:30");
  r = tt_reading(3, 45, STAGE_QUARTER);
  expect(&r, 4, TT_PIE, TT_SIDE_ABOVE, 1, 4, 0, "stage 2 3:45");
  r = tt_reading(3, 45, STAGE_QUARTER_SPOKEN);
  expect(&r, 4, TT_STACK, TT_SIDE_ABOVE, 1, 4, 0, "stage 3 3:45");
  r = tt_reading(3, 30, STAGE_QUARTER_SPOKEN);
  expect(&r, 3, TT_STACK, TT_SIDE_BELOW, 1, 2, 0, "stage 3 3:30");
  r = tt_reading(3, 40, STAGE_TEN);
  expect(&r, 4, TT_NUMBER, TT_SIDE_ABOVE, 0, 0, 20, "stage 4 3:40");
  r = tt_reading(3, 50, STAGE_TEN);
  expect(&r, 4, TT_NUMBER, TT_SIDE_ABOVE, 0, 0, 10, "stage 4 3:50");
  r = tt_reading(3, 55, STAGE_FIVE);
  expect(&r, 4, TT_NUMBER, TT_SIDE_ABOVE, 0, 0, 5, "stage 5 3:55");
  r = tt_reading(3, 35, STAGE_FIVE);
  expect(&r, 4, TT_NUMBER, TT_SIDE_ABOVE, 0, 0, 25, "stage 5 3:35");

  /* Hour wraps: 11:45 names twelve, 12:45 names one, midnight is twelve. */
  r = tt_reading(11, 45, STAGE_QUARTER);
  expect(&r, 12, TT_PIE, TT_SIDE_ABOVE, 1, 4, 0, "stage 2 11:45 -> twelve");
  r = tt_reading(11, 45, STAGE_QUARTER_SPOKEN);
  expect(&r, 12, TT_STACK, TT_SIDE_ABOVE, 1, 4, 0, "11:45 -> twelve");
  r = tt_reading(12, 45, STAGE_QUARTER_SPOKEN);
  expect(&r, 1, TT_STACK, TT_SIDE_ABOVE, 1, 4, 0, "12:45 -> one");
  r = tt_reading(0, 5, STAGE_FIVE);
  expect(&r, 12, TT_NUMBER, TT_SIDE_BELOW, 0, 0, 5, "00:05 -> twelve");
  r = tt_reading(23, 45, STAGE_QUARTER_SPOKEN);
  expect(&r, 12, TT_STACK, TT_SIDE_ABOVE, 1, 4, 0, "23:45 -> twelve");

  /* Flooring is exact: each reading starts on its landmark, never before. */
  r = tt_reading(3, 14, STAGE_QUARTER_SPOKEN);
  expect(&r, 3, TT_NONE, TT_SIDE_NONE, 0, 0, 0, "3:14 is still o'clock");
  r = tt_reading(3, 15, STAGE_QUARTER_SPOKEN);
  expect(&r, 3, TT_STACK, TT_SIDE_BELOW, 1, 4, 0, "3:15 is quarter past");
  r = tt_reading(3, 44, STAGE_QUARTER_SPOKEN);
  expect(&r, 3, TT_STACK, TT_SIDE_BELOW, 1, 2, 0, "3:44 is half past");
  r = tt_reading(3, 45, STAGE_QUARTER_SPOKEN);
  expect(&r, 4, TT_STACK, TT_SIDE_ABOVE, 1, 4, 0, "3:45 is quarter to");

  /* The quiz must be able to tell two readings apart. */
  TtReading a = tt_reading(3, 45, STAGE_QUARTER_SPOKEN);
  TtReading b = a;
  check(tt_same_reading(&a, &b), "identical readings compare equal");
  b.side = TT_SIDE_BELOW;
  check(!tt_same_reading(&a, &b), "the side matters");
  b = a;
  b.hour = 5;
  check(!tt_same_reading(&a, &b), "the hour matters");
  b = a;
  b.symbol = TT_NUMBER;
  b.num = 0;
  b.den = 0;
  b.value = 5;
  check(!tt_same_reading(&a, &b), "the symbol matters");

  if (s_failures) {
    printf("%d failure(s)\n", s_failures);
    return 1;
  }
  printf("stage: all readings ok\n");
  return 0;
}
