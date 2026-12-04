# Toddler Time — agent notes

Context for anyone picking this up cold. Built 2026-12-02 from the mockup
session in `shots/` (gitignored).

## What this is

A first clock for a child. The hour is big; the minutes are a small fraction
**above** the hour for “to” and **below** it for “past”. Five stages round the
time from half hours to five minutes. One setting, **Stage**, persisted on the
watch.

Targets **aplite, basalt, flint, chalk, diorite, emery and gabbro**. One C file,
a pure-integer stage header, a pure-integer geometry header, a bundled Roboto
Bold (digits only) and a 25×25 launcher icon. The phone side opens a hosted
settings page.

## Decisions, and why

- **The hour is the one you say.** At 3:45 the big number is `4`. Stage 2 gets
  there for its :45 only, with a quarter pie above it; from stage 3 every "to"
  reading names the next hour. This is the spoken form, not the digital one.
  Stages 1–2 otherwise keep the current hour because they are about fractions
  of the hour. The hour is never shown alone until it has actually struck, so
  the face never claims “four o’clock” early.
- **Floor, not nearest.** The face changes exactly on the landmark and never
  names a time that has not happened. A reading is stale for the rest of its
  step; that is what the coarse stage is for.
- **The hour is pinned to the centre.** The small mark moves above or below it.
  Centring the whole phrase would look more balanced but would move the hour
  about 50px between “half past” and “quarter to”. Calm wins.
- **Pie at stages 1–2, written fraction from stage 3.** The pie is the
  pre-reader step; the stacked `1/4` is the notation step and leans into the
  numbers. No pie exceeds ½ — the ¾ pie that once sat under the clock hour at
  :45 matched no spoken phrase a child ever hears and has been replaced by
  “¼ above the next hour”. 15 and 30 stay fractions at every stage, so the
  face never shows a minute count above 30.
- **Bundled Roboto Bold, not the system font.** The system numeral tops out at
  49px, which was too soft. The mockups used 63px on the 144px screens. The
  bundled font is digits only, so the resource is small. Roboto is Apache 2.0;
  `resources/fonts/LICENSE.txt` must stay.
- **Monochrome, AA off, no animation.** Same house rules as Bauhaus and
  Porthole. Redrawn once a minute (`MINUTE_UNIT`).
- **One setting, not two.** The stage ladder folds in the clock-hour → spoken-
  hour progression. A separate “Hour” control would allow clock mode at ten
  minutes, which brings back `40` and `50` — exactly what the face avoids.
- **Toddler Time** is the working name. The face was built for one
  three-year-old; the store copy should say so.

## The grammar

`stage.h` is pure integer logic. For a given `(hour24, minute, stage)` it
returns the named hour, the symbol, the side and the offset:

| Stage | Step | 0 | 15 | 30 | 45 |
|---|---|---|---|---|---|
| 1 · half | 30 | `3` | — | `3` + ½ pie below | — |
| 2 · quarters pie | 15 | `3` | `3` + ¼ pie below | `3` + ½ pie below | ¼ pie above `4` |
| 3 · quarters spoken | 15 | `3` | `3` + 1/4 below | `3` + 1/2 below | 1/4 above `4` |
| 4 · ten | 10 | `3` | — | `3` + 1/2 below | — |
| 5 · five | 5 | `3` | `3` + 1/4 below | `3` + 1/2 below | 1/4 above `4` |

At stage 4 the other readings are `10`/`20` below and `20`/`10` above; at stage
5 they are `5`/`10`/`20`/`25` below and `25`/`20`/`10`/`5` above. The “to” hour
wraps 11→12, 12→1 and 23→12.

`test/test_stage.c` walks every minute of every stage and pins the readings
that define the ladder.

## Geometry

`geometry.h` is pure integer maths; `test/test_geometry.c` compiles the same
header on the host. Everything follows the hour’s pixel height:

| Platform | Screen | Hour | Ink | Small | Ink | Stack | Pie | Gap |
|---|---|---|---|---|---|---|---|---|
| aplite | 144×168 | 63 | 45 | 25 | 17 | 40 | 29 | 4 |
| basalt | 144×168 | 63 | 45 | 25 | 17 | 40 | 29 | 4 |
| flint | 144×168 | 63 | 45 | 25 | 17 | 40 | 29 | 4 |
| diorite | 144×168 | 63 | 45 | 25 | 17 | 40 | 29 | 4 |
| chalk | 180×180 | 72 | 51 | 29 | 20 | 46 | 33 | 5 |
| emery | 200×228 | 88 | 63 | 35 | 24 | 57 | 40 | 6 |
| gabbro | 260×260 | 100 | 71 | 40 | 27 | 63 | 46 | 7 |

The hour’s ink is centred in the visible area. The small mark’s near edge sits
`gap` from the hour’s ink. The host test asserts both are inside the visible
area, the gap is exact, the mark is on the correct side, and the hour stays
pinned on a full glass.

Quick View: if the pinned hour would put the mark outside the unobstructed
rectangle, the whole phrase recentres. The test exercises 117px (a Time) and
169px (a Time 2) where the phrase fits.

## Type and the glyph limit

The bundled font is `resources/fonts/Roboto-Bold.ttf`, built as four hour
resources and four small ones, each with `characterRegex: "[0-9]"`.

**The SDK caps a glyph by platform.** Aplite, Basalt, Chalk, Diorite and Flint
allow 256 bytes; Emery and Gabbro allow 512. A 76px hour failed on Chalk
(262 > 256), so Chalk is 72px. A 114px hour failed on Gabbro (571 > 512), so
Gabbro is 100px. If you change a pixel height, rebuild; the error names the
codepoint and the limit.

The text box is taller than the ink and the digits sit low in it. `tt_lift()`
is the measured lift: `(px * 15 + 50) / 100`. On Basalt at 63px the “3” ink
came out 46px tall with its centre at 84.5px (the screen centre is 84). The pie
was 29px at rows 110–138, exactly the nominal gap. If the font or a size
changes, re-measure with a screenshot rather than trusting the number.

## Quiz mode

- `tap_handler` subscribes to the firmware tap service. A second event within
  400ms opens a quiz; a single tap while the quiz is showing dismisses it.
- `start_quiz` picks a random real hour and a random landmark at the current
  stage, re-rolling up to 8 times if it matches the real reading. It reuses
  `tt_reading`, so the quiz is always inside the stage.
- **Quiz mode inverts the face.** `canvas_update` picks `GColorBlack` paper and
  `GColorWhite` ink while `s_quiz`; `draw_pie` takes the ink colour so the ring
  and sector invert too. There is no border, badge or extra element: the
  layout and the reading are untouched, and the flip itself is the signal.
  This is also why the mode works on the round and 1-bit screens.
- A one-shot `app_timer` clears it after 45 seconds. The timer is cancelled on
  dismiss and on unload.
- `rand()` is seeded from `time(NULL)` in `window_load`.
- The emulator cannot inject a tap (`emu-accel` only tilts or feeds raw data),
  so the dev message key **Test** (10001) starts a quiz with `1` and dismisses
  it with `0`. It is not on the settings page.
- If a real watch reports one physical knock as two events, raise the required
  count in `tap_handler`; the double-tap window is the only guard against
  accidental triggers.

## Settings

| Setting | Id | Values | Default |
|---|---|---|---|
| Stage | 10000 | 0 half, 1 quarters pie, 2 quarters written, 3 ten, 4 five | 0 |
| Test | 10001 | 1 quiz, 0 dismiss | dev only |

- Persist key **1**.
- `TT_STAGE_OVERRIDE` in `variant.h` pins a stage at build time for
  screenshots; `-1` uses the persisted value.
- The watch sends its stage to the phone on launch (`send_stage()`). The phone
  mirrors it and pushes only on Save. Do not push from the JS ready handler.
- The hosted page is `docs/toddler-time/config.html`, generated by
  `scripts/config-page.js`. `test/run.sh` runs `--check`. After changing the
  page, run `node scripts/config-page.js --write` and bump the `?v=` in
  `src/pkjs/index.js`.
- `MESSAGE_KEY_Stage` is 10000 because it is the only key. Adding a key
  renumbers alphabetically; read `build/js/message_keys.json`.

## Build, run, test

```sh
cd toddler-time
pebble build
pebble install --emulator basalt
pebble emu-set-time --emulator basalt --utc 15:45:00
pebble send-app-message --emulator basalt --int 10000=2   # stage 0..4
pebble screenshot --no-open --emulator basalt /tmp/out.png
./test/run.sh
```

`scripts/capture-screenshots.sh` rebuilds the six Basalt store shots at exact
display size. `screenshots/` names them `<platform>_<version>_<pose>.png`.

## Gotchas

- **The emulator keeps its flash.** `pebble kill && pebble wipe`, then
  reinstall, if the screen shows the launcher or another face.
- **Set the time after installing.** Installing launches the face with whatever
  clock the emulator had; setting it afterwards pushes a tick.
- **The stage is persisted.** `pebble send-app-message` is the fast way to
  switch; a cold install keeps the last stage. Send stage 0 before capturing
  the “half hours” shot.
- **`pebble screenshot` does not create directories.**
- **Round screenshots are RGBA** with transparent corners; the emulator's mask,
  not the face.
- **Aplite lacks the unobstructed-area APIs.** Both uses are behind
  `_PBL_API_EXISTS_*` guards; aplite draws the full face.
- **Chalk reports no obstruction**, so it never reflows.
- **`pebble install` must run from `toddler-time/`**, not the repo root.
- **The launch icon is 25×25 on an opaque tile.** Regenerate with
  `python3 scripts/make-menu-icon.py`; `pebble clean` if a resource config
  change leaves a stale `.pbpack`.

## Publishing state

Version **0.1.1**, latest **listed** release, published 2026-12-03. 0.1.0 was
the first build on 2026-12-02.

- App ID: `ced42b718bcc4091916004ba`
- App page: https://apps.rePebble.com/ced42b718bcc4091916004ba
- The UUID `ce084203-5afa-4ba3-a2b7-79358a174bd3` is frozen at this submission.
- The app is `visible: true`, `unlisted: false` (listed on 2026-12-03). The
  5.1.2 CLI hardcodes `visible: true` / `isPublished: true`; the visibility is
  managed through the dashboard API, and the exact commands are in `STORE.md`.
- The settings page is the `/ten-forty/` Pages path. `/pebble/` is a 404.
- 0.1.1 is the same face, rebuilt for the current store host. The store page
  now shows 0.1.1, but its PBW link still names the old
  `appstore-api.rebble.com` host, which is down; the new
  `appstore-api.rePebble.com` serves the same asset. Until the old host
  recovers, install with Dev Connection / `pebble install --cloudpebble`.
- Next: install on the Time Steel, verify the five stages, the settings page
  and the double-tap quiz.

`watchapp.watchface` is true and cannot change after submission. Store copy is
in `STORE.md`.
