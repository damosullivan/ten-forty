# Bauhaus — agent notes

Context for anyone picking this up cold. Built 2026-11-16 from `SPEC.md`; the
four styles and settings page were added 2026-12-02.

## What this is

A vector instrument dial for Pebble. A white dial, a 2px black ring, eleven ticks
and a 7x7 triangle at 12, two baton hands, and a date. No numerals on the dial,
no logo, no second hand, no animation.

One setting selects one of four styles:

| Value | Style | Date |
|---|---|---|
| 0 | Black date | black window at 3, white day number |
| 1 | Red date | dark red window at 3; black on 1-bit screens |
| 2 | Inverted | black field, white ink, white window, black number |
| 3 | Date below | no window; `TUE 16` under the dial; dial shifted up |

Fresh installs default to **1 (red)**; an existing saved style wins. Black
remains available in the settings page.

Targets **aplite, basalt, flint, chalk, diorite, emery and gabbro**. The face is
one C file plus a pure-integer geometry header; the only resource is the 25x25
launcher icon. The phone side is one JS file that opens the hosted settings
page. There is no AppMessage key other than `Style`.

## Decisions, and why

- **Four styles, one selector.** The first build (1.0.0) had no settings. The
  red date was wanted later; four separate builds or four store listings would
  be worse than one style value. The four styles come from the concept sheet.
- **Red is the default from 1.1.2.** GColorDarkCandyAppleRed on the colour
  screens; black on aplite/diorite, where red does not exist. A fresh install
  opens red; an existing saved style wins. The settings page says so.
- **Inverted is the sheet's dark variant**, not a separate theme axis. The date
  window goes white with black digits.
- **Date below follows the sheet's `TUE 16`.** It is the one style that carries
  a weekday; the other three are day-number only. The sheet is the reason.
- **Date below moves and shrinks the dial.** On a rectangle the dial moves up
  and keeps its 120px reference size. On chalk and gabbro it also shrinks so the
  line clears the narrowing round chord: 140px on chalk, 206px on gabbro.
- **Quick View drops the date first.** For date-at-3 this is the old behaviour;
  for date-below it also puts the dial back in the centre of the visible area.
  Chalk reports no obstruction; aplite has no Quick View API.
- **Aplite and diorite are included.** Vectors and the system font work on the
  1-bit screens. Aplite uses 3.7KB of its 24KB RAM.
- **Antialiasing is off.** Every platform renders the same crisp black/white
  dial; AA would soften the batons and the 1-bit edges.
- **Thicker lines after real-watch testing.** The 1px ring and ticks and the
  3/2 hands read as hairlines on the watch. The ring and ticks are now 2px and
  the batons 4/3, and the 3 o'clock tick is back outside the date window. The
  original 1px numbers are in `SPEC.md`'s history note.

## Geometry

The reference is the concept sheet: a 120px dial on a 144x168 screen. Every
length scales with the dial: `bh_scale(v) = round(v * dial / 120)`. The dial is
`round(120 * screen_width / 144)`, forced even so the centre lands on a pixel.

| Element | 120px reference |
|---|---|
| Dial | 120 diameter, centred, 2px ring |
| Ticks | 2px wide, 4 long, ending 1px inside the ring; 6 and 9 are 6 long; the 3 tick sits outside the date window |
| Triangle | 7 wide, 7 tall, tip 5 inside the ring, base 12 inside |
| Hour hand | 30 long, 4 thick, round tip |
| Minute hand | 48 long, 3 thick, round tip |
| Centre cap | 4 diameter |
| Date window | 22x14, right edge 45 from the centre (0.75R), vertically centred |
| Date type | system Gothic bold, about 10px; digits' ink ~9px tall |

| Platform | Screen | Dial | r | Date | Hour | Minute | QV dial |
|---|---|---|---|---|---|---|---|
| aplite | 144x168 | 120 | 60 | 22x14 | 30/4 | 48/3 | n/a |
| basalt | 144x168 | 120 | 60 | 22x14 | 30/4 | 48/3 | 108 |
| flint | 144x168 | 120 | 60 | 22x14 | 30/4 | 48/3 | 108 |
| chalk | 180x180 | 150 | 75 | 28x18 | 38/5 | 60/4 | 150 |
| diorite | 144x168 | 120 | 60 | 22x14 | 30/4 | 48/3 | 108 |
| emery | 200x228 | 166 | 83 | 30x19 | 42/6 | 66/4 | 160 |
| gabbro | 260x260 | 216 | 108 | 40x25 | 54/7 | 86/5 | 114 |

The date-below style reserves a line under the dial. The dial is reduced only
if the block (dial + line + gap) would not clear the screen edges; the round
screens get 14px of total air, the rectangles 8px:

| Platform | Below dial | Line | Gap |
|---|---|---|---|
| aplite/basalt/flint/diorite | 120 | 18 | 4 |
| chalk | 140 | 21 | 5 |
| emery | 166 | 25 | 6 |
| gabbro | 206 | 31 | 7 |

`test/test_geometry.c` compiles the same header and asserts every window, the
dial, the below line and the Quick View shrink for every platform.

## Settings and ids

- **AppMessage key:** `Style`, id **10000**. It is the only key, so the
  alphabetical assignment is trivial. Read the built
  `build/js/message_keys.json` rather than hardcoding it in scripts.
- **Persist key:** 1. Values 0–3, default 0. Hand-allocated; this project is new,
  so there are no retired keys to avoid.
- **The watch owns the setting.** It persists the style and pushes it to the
  phone on launch. The phone mirrors it in localStorage and only sends a value
  when the user saves the page. Do not push from JS `ready`; that used to
  overwrite the watch in Ten Forty.
- **The settings page** is `docs/bauhaus/config.html`, generated by
  `scripts/config-page.js` and committed. It is four preview cards, one Save
  button. The current style arrives in the URL fragment; Save returns
  `{Style:n}` through `pebblejs://close`.
- **Live URL:** `https://damosullivan.github.io/ten-forty/bauhaus/config.html?v=1.1.2`.
  The GitHub repository is still named **ten-forty**; `/pebble/` is a 404. If
  the repo is renamed, update `CONFIG_URL` in `src/pkjs/index.js` and the path
  comment in the generator. Pages caches HTML, so bump the `?v=` when the page
  changes.
- **iOS** refuses a `data:` URI in the config webview, which is why the page is
  hosted as a real file.

## How the drawing works

The whole face is drawn into one full-screen canvas layer, once at load and once
a minute (`MINUTE_UNIT` only — no timer between minutes).

Colour helpers choose the field, ink and date colours from `s_style`. The date
window sets the fill colour, so the ink fill is restored before the hands; if it
is not, a red window turns the hand caps and centre dot red too.

Four rasterisation choices are load-bearing:

- **The ring is 120 short chords, not `graphics_draw_circle`.** With AA off,
  `graphics_draw_circle` leaves gaps at 1-bit. Two concentric runs at r and r-1
  give the 2px stroke.
- **Ticks are two parallel 1px lines.** A stroke width of 2 is rounded to 3 by
  the graphics primitives, which is too heavy for a 4px mark. The 3 o'clock
  tick is drawn like the rest; it sits outside the date window.
- **The hands are scanline-filled quads, not GPath.** `gpath_draw_filled`
  under-covers a 3px-wide quad; parallel 1px lines stripe. The half-open edge
  rule stops a horizontal 3px hand from gaining an extra row.
- **The triangle is filled row by row.** GPath turned a 7x7 triangle into 5x5.
- **The date digits are drawn after the hands.** The window swallows the hand;
  at 3:15 the number stays whole. The date-below line is drawn last too.

The date font is chosen by dial size: Gothic 14 bold at 120, Gothic 18 bold at
140/150/166, Gothic 24 bold at 206/216. The window digits are centred and lifted
3px. The below line is centred in its reserved strip and lifted 3px; if the font
or strip changes, re-measure the white/black ink margins rather than trusting
the number.

The date-below string is `UPPERCASE WEEKDAY + day`, e.g. `TUE 16`. The other
styles format just the day number.

## Build, run, test

```sh
cd bauhaus
pebble build                         # -> build/bauhaus.pbw, all seven
pebble install --emulator basalt
pebble emu-set-time --emulator basalt 10:10:00
pebble send-app-message --emulator basalt --int 10000=1
pebble screenshot --no-open --emulator basalt /tmp/out.png
./test/run.sh                        # geometry + config-page drift
node scripts/config-page.js --write  # after changing the page
./scripts/capture-screenshots.sh     # 1.1.2 store set, exact display size
../scripts/build-all.sh              # every face in the monorepo
```

`screenshots/` holds four styles per colour platform and three on aplite/diorite.
Red is the default and leads the colour set; on the 1-bit screens it renders
black, so those platforms get the red-fallback, inverted and below shots. The
1.1.2 set is the current one; the older sets remain for history. The date is
pinned to 2027-11-16, a Tuesday, so the below line reads `TUE 16` like the
sheet. `images/style-*.png` are 2x README copies of the basalt set, red first.

Round-platform screenshots are RGBA with transparent corners; that is the
emulator's screen mask, not the face.

## Gotchas

- **Aplite lacks the unobstructed-area APIs.** `layer_get_unobstructed_bounds`
  and `unobstructed_area_service_subscribe` are absent; both uses are guarded.
- **Chalk reports no obstruction**, so it never reflows. Gabbro does: Quick View
  leaves room for a 114px dial.
- **The settings page is generated.** Do not hand-edit
  `docs/bauhaus/config.html`; `test/run.sh` fails on drift.
- **The GitHub repo is still ten-forty.** The `/pebble/` Pages URL used by Ten
  Forty is a 404; Bauhaus uses the working `/ten-forty/` path. Update both if
  the repo is renamed.
- **Set the time and style after installing on the emulator.** Installing
  launches the face with the emulator's clock and stored style; the tick and
  AppMessage update it.
- **`pebble screenshot` does not create directories.** `mkdir -p` first.
- **The SDK warns about `usesPermissions`.** The JS only opens the hosted page
  and uses localStorage; it needs no permission. The warning is expected. Do not
  add Internet just to silence it, and do not use `manifestVersion: 1` unless the
  permission model actually gets in the way.
- **Emulator hygiene.** `pebble kill && pebble wipe`, then reinstall, if the
  screen shows the launcher or another face.
- **The UUID is permanent.** `93c8b851-8d18-4fbf-8050-a6efb9c1023f`, frozen at
  the 1.0.0 submission.
- **Name check done.** The store already has a watchface called "Bauhaus" (an
  abstract red-disc/blue-field composition). The name is kept deliberately;
  "Bauhaus Dial" is the checked fallback. See `STORE.md`.

## Publishing state

- **1.0.0** submitted **2026-12-02**, then superseded by 1.1.0.
  App ID `67423f32b19d41b7b0732c6b`,
  page https://apps.rePebble.com/67423f32b19d41b7b0732c6b.
- **1.1.0** submitted with the four styles, the settings page and 26 screenshots.
- **1.1.1** submitted **2026-12-02** with the thicker 2px ring/ticks, 4/3 hands
  and the restored 3 o'clock tick; listed on 2026-12-03.
- **1.1.2** is the latest store release, submitted and listed **2026-12-03**.
  Red date is the fresh-install default (existing saved styles win), the
  settings page defaults to red, and the store set is red-first. The listing
  description names red as the default. The app is listed
  (`unlisted: false`, `visible: true`).
- **CLI bug:** `pebble-tool` 5.1.2 ignores `--is-published`; it hardcodes
  `isPublished: "true"` and creates apps `visible: "true"`. Check the dashboard's
  `unlisted`/`visible` after a publish and use `visibility=unlisted` or
  `visibility=listed` through the dashboard API if needed.
- Dashboard: https://developer.rebble.com/dashboard
