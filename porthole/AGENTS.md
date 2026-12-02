# Porthole — agent notes

Context for anyone picking this up cold. Built 2026-11-16 as an exploration.

## What this is

A watch face with no dial. Two solid black circular windows on a white field:
the hour window on an inner ellipse at the hour-hand angle, the minute window
on an outer one at the minute-hand angle. Each carries its own number, knocked
out in the system font. Nothing else is drawn.

Targets **aplite, basalt, flint, chalk, diorite, emery and gabbro**. One C file
plus a pure-integer geometry header; the only resource is the 25x25 launcher
icon. No phone-side JS, no settings, no AppMessage keys.

## Decisions, and why

- **No dial.** The first build had a ring, twelve ticks and a 12 triangle; the
  windows rode inside a chapter ring. It looked like a watch face wearing two
  bubbles. With the dial gone the windows are the face, and the blank field is
  the second half of the design. See `SPEC.md` for the rejected variants.
- **Solid windows, not outlined.** A white disc with a 1px rim reads as a
  lens; on the 1-bit screens the rim is ragged and the number loses contrast.
  A black disc is the window, and the white number is what shows through it.
- **The hour window is smaller and on a shorter orbit.** Two signals for the
  same fact — the pair should read like a short hand and a long hand.
- **An ellipse, not a circle.** On the tall screens the orbit fills the glass
  instead of leaving bands top and bottom; on square screens it is a circle.
  The distortion of the dial angle is a few degrees and nothing on screen
  measures it.
- **No settings, no date, no seconds, no animation.** Redrawn once a minute.
- **The window size stops at 46px.** That is where the system type stops: there
  is no Gothic larger than 24 bold, and past 46 the digits would swim.

## Geometry

`src/c/geometry.h` is pure integer maths and holds every length.
`test/test_geometry.c` compiles the same header on the host and asserts:

- every window is even-sized and inside the visible area, full and obstructed;
- the minute window is the larger one and rides outside the hour;
- the two windows never come closer than 2px (full) or 1px (obstructed) at any
  of the 720 real poses;
- Quick View never grows a window and never takes it below 14px.

| Platform | Screen | Minute | Orbit (rx,ry) | Hour | Orbit (rx,ry) | Type |
|---|---|---|---|---|---|---|
| aplite | 144x168 | 34px | 52,64 | 28px | 18,28 | 18 bold |
| basalt | 144x168 | 34px | 52,64 | 28px | 18,28 | 18 bold |
| flint | 144x168 | 34px | 52,64 | 28px | 18,28 | 18 bold |
| diorite | 144x168 | 34px | 52,64 | 28px | 18,28 | 18 bold |
| chalk | 180x180 | 42px | 66,66 | 34px | 25,25 | 24 bold |
| emery | 200x228 | 46px | 74,88 | 38px | 29,39 | 24 bold |
| gabbro | 260x260 | 46px | 104,104 | 38px | 46,46 | 24 bold |

The minute window is `34 * screen_w / 144`, capped at 46. The hour window is
84% of it. The orbit is the glass minus half a window minus a 3px margin; the
hour orbit is 45% of that, then clamped so the gap between the two is at least
`(min + hour) / 2 + 3`. The clamp binds on the narrow screens (the x axis is
the shorter one, so the hour orbit is flatter than the minute's) and again when
Quick View shortens the glass: without it the tracks converge and the windows
touch near 06:00.

Quick View: the window shrinks only as far as the height forces it
(`ap <= (vis.h - 22) * 100 / 284`), then type picks itself from the size. On a
Time at 18:30 the windows stay full size and the inner orbit is clamped; on a
Round 2 they shrink to fit. Chalk reports no obstruction.

## How the drawing works

- The windows are `graphics_fill_circle`. Antialiasing is off everywhere, so
  the edges are hard and identical on every platform.
- The numbers are centred on the window and then lifted: the reported text box
  is taller than the digits and the digits sit low in it. The lift is 4px at
  24 bold, 3px at 18 bold, 2px at 14 bold, measured from the emulator by
  counting the white ink's top and bottom margins at 4x. They must come out
  equal; if the font or the window changes, re-measure rather than guess.
- `draw_circle_chords` is kept for the outlined variant behind
  `WINDOW_SOLID 0`. It exists because `graphics_draw_circle` leaves gaps at
  1-bit.
- The minute angle is `minute * TRIG_MAX_ANGLE / 60`; the hour angle is
  `hour%12 * TRIG_MAX_ANGLE/12 + minute * TRIG_MAX_ANGLE/720`, so the hour
  window creeps half a degree a minute.

## Build, run, test

```sh
cd porthole
pebble build
pebble install --emulator basalt
pebble emu-set-time --emulator basalt "$(date -d '2026-11-16 02:45' +%s)"
pebble screenshot --no-open --emulator basalt /tmp/out.png
./test/run.sh                     # host geometry check
./scripts/capture-screenshots.sh  # store set, exact display size
```

Quick View is testable without a notification:

```sh
pebble emu-set-timeline-quick-view --emulator basalt on
# ... set a time, screenshot, then:
pebble emu-set-timeline-quick-view --emulator basalt off
```

## Gotchas

- **Aplite lacks the unobstructed-area APIs.** Both uses are behind
  `_PBL_API_EXISTS_*` guards; aplite draws the full face.
- **Chalk reports no obstruction**, so it never reflows.
- **Set the time after installing.** Installing launches the face with whatever
  clock the emulator had; setting it afterwards pushes a tick.
- **Emulators keep their flash.** `pebble kill && pebble wipe`, then reinstall,
  if the screen shows the launcher or another face.
- **`pebble screenshot` does not create directories.** `mkdir -p` first.
- **Round screenshots are RGBA** with transparent corners; the emulator's mask,
  not the face.
- **The digit centring is a measured constant**, not arithmetic on the line
  height. Bauhaus arrived at 3px for the same reason.

## State

Version **0.1.0**, prototype, never submitted. The UUID
`8f50532f-8164-4024-8067-2d839a1cca73` is a placeholder: freeze it at
submission, it is permanent afterwards. Screenshots are captured but the store
copy is not written; `watchapp.watchface` is already true and cannot change
after submission.
