# Toddler Time — watch face spec

Working name: **Toddler Time**. A first clock for a child who knows the hour
but not the minutes. The hour is big; the distance from it is a small fraction,
above for “to” and below for “past”.

## The idea

A three-year-old can read `3` but not `37`. The face never asks her to. It
rounds to a landmark and says the time the way a parent says it:

- the **big number** is the hour you say;
- the **small mark** is how far from that hour;
- **above** means still to come (“to”), **below** means already gone (“past”);
- **nothing** means exactly on the hour.

At 3:45 the big number is `4`, with `1/4` above it. At 4:15 it is `4` with
`1/4` below. The same `4` with the quarter on either side is the whole
before/after lesson in one picture.

The offset is always 5, 10, 15, 20, 25 or 30, so the minute count never goes
above 30. The only numbers the face ever shows as a distance are 5, 10, 20 and
25; 15 and 30 are fractions. Across the ladder the new numbers are 11, 12, 20
and 25.

## The five stages

| Stage | Step | Readings/hour | Mark | Example |
|---|---|---|---|---|
| 1 · Half hours | 30 | 2 | pie | `3` with a half-pie below |
| 2 · Quarters, pies | 15 | 4 | pie | `3` with a quarter-pie below; quarter-pie above `4` |
| 3 · Quarters, written fractions | 15 | 4 | written fraction | `1/4` above `4` |
| 4 · Ten minutes | 10 | 6 | fraction + numbers | `20` above `4` |
| 5 · Five minutes | 5 | 12 | fraction + numbers | `25` above `4` |

Stages 1–2 keep the **current** hour for "past" and show the elapsed fraction
below it; no pie ever exceeds half. Stage 2's :45 names the **next** hour with
a quarter pie above it, and stage 3 writes the same reading as a fraction:
3:45 becomes `¼` pie above `4` at stage 2 and `1/4` above `4` at stage 3,
while 3:30 is still `½` below `3`. Stages 4–5 add the ten- and five-minute
distances.

The progression is deliberate:

1. the hour and the half;
2. fractions of the hour (quarter, half), with the quarter-to pie as the
   first step toward the next hour;
3. the same quarter written above the next hour;
4. counting by tens;
5. counting by fives.

## Flooring

The reading floors to the stage’s landmark. The face changes exactly on the
landmark — 3:45:00 becomes “quarter to four” — and never names a time that has
not happened. The price is that a reading is stale for the rest of its step;
at the half-hour stage, 3:50 still says “half past three”. That is the coarse
level doing its job, and the parent supplies “nearly four”.

## Quiz mode

The face is also a flashcard. **Double-tap the watch** and it shows a random
reading at the current stage: a random hour and a random landmark, never the
real reading itself. The parent asks “what’s this time telling us?” and the
child reads it. A single tap dismisses it; after 45 seconds it reverts on its
own, so a forgotten quiz never leaves a wrong time on the wrist.

The randomness is the point. The real time repeats the same handful of
readings all day, so a child can learn those by memory. A random reading tests
the grammar — the hour, the fraction and the side — and lets the parent ask the
second question: “what would we be doing at half past seven?”

The whole face **inverts** while the quiz is showing: white ink on a black
field. It is the strongest mode signal that adds no element at all. A border
would become a ring on a round screen and read as a dial; a badge is easy to
miss at a glance and means nothing to a pre-reader. Inversion keeps the layout
and the reading identical, works on every shape and every 1-bit screen, and
makes the return to the real time visible as the screen flips back.

No touchscreen: the Pebble’s accelerometer runs the firmware’s tap service,
which reports a sharp knock. Two events inside 400ms open the quiz. The service
is low-power and event-driven, not raw sampling.

## Layout

The hour’s ink is pinned to the centre of the visible area. The small mark
sits above or below it with a measured gap. The hour never moves when the
fraction changes side, because a 50px jump between “half past” and “quarter
to” would make a calm face kinetic.

The consequence is asymmetry: “quarter to four” is top-heavy, “half past
three” bottom-heavy. The empty half reads as the pause in the phrase.

Quick View shortens the glass. When the pinned hour would put the mark outside
the visible area, the whole phrase recentres in the unobstructed rectangle.
That is the only time the hour moves.

## The marks

- **Pie** (stages 1–2): a ringed disc with the filled sector starting at 12 and
  sweeping clockwise. Stage 2 at :45 is a three-quarter pie — the elapsed part
  of the hour. The wedge follows the side, so a “to” pie would end at 12.
- **Written fraction** (stages 3–5): a numerator, a 2px bar and a denominator,
  built from the bundled digit font. `1/4` and `1/2` only. Under the hour it
  reads as a mixed number — 3½ — which is a useful second way to see 3:30.
- **Number** (stages 4–5): 5, 10, 20 or 25, set in the same font as the
  fraction. “Twenty to four” is `20` above `4`.

## Type

The system numeral font tops out at Roboto Bold 49, which was too soft for the
face the mockups established. The face bundles **Roboto Bold** at one size per
screen:

| Screen | Hour | Fraction / number |
|---|---|---|
| 144×168 (Aplite, Basalt, Flint, Diorite) | 63px | 25px |
| 180×180 (Chalk) | 72px | 29px |
| 200×228 (Emery) | 88px | 35px |
| 260×260 (Gabbro) | 100px | 40px |

The font is digits only (`[0-9]`), so the resource stays small and every glyph
fits the SDK’s per-platform glyph limit. Roboto is Apache 2.0; the licence is
in `resources/fonts/LICENSE.txt`.

Monochrome, black on white, antialiasing off. No colour, no seconds, no date,
no animation. Redrawn once a minute.

## Settings

One setting: **Stage**, 0–4, persisted on the watch. The phone page is hosted
on GitHub Pages (`docs/toddler-time/config.html`) because iOS refuses a `data:`
URI in the config webview. The watch owns the value and sends it to the phone
on launch; the phone never pushes on startup.

## Platform

Targets aplite, basalt, flint, chalk, diorite, emery and gabbro. The 1-bit
screens are first class: the hour is a font and the fraction is type and
vectors, so there is nothing to dither.

Quick View: the phrase recentres; the hour is not shrunk because the bundled
font has no smaller size. On the shortest obstruction the mark is checked
against the visible height by the host test.

## Non-goals

A dial, hands, ticks, numerals around a ring, a date, a second hand, colour,
animation, a “nearly” state, a 24-hour mode, localisation. The face is a
scaffold for spoken time, not an analogue clock; Bauhaus and One Hand are the
faces to move to when she is ready for hands.

## Open questions

- Does the quarter’s pie need the directional wedge, or is the side enough?
  Stages 1–2 are always “past”, so the wedge direction is not exercised in the
  shipped ladder; the code keeps it for a future “to” pie.
- A “compact” Quick View for Gabbro when the visible height drops below the
  full phrase (the host test skips heights the phrase cannot fit).
- The name and the store listing. The face was built for one three-year-old;
  the store copy should tell that story without pretending to be a curriculum.
