# Store listing — Bauhaus

## Facts

- **Name:** Bauhaus
- **UUID:** `93c8b851-8d18-4fbf-8050-a6efb9c1023f` (frozen at the 1.0.0 submission)
- **App ID:** `67423f32b19d41b7b0732c6b`
- **App page:** https://apps.rePebble.com/67423f32b19d41b7b0732c6b
- **Version:** 1.1.2 is the latest submitted release
- **Category:** Watchface
- **Platforms:** aplite, basalt, flint, chalk, diorite, emery, gabbro
- **Settings:** one style, four values — red date (1, the default on colour
  screens), black date (0), inverted (2), date below (3). The watch stores the
  choice; an existing saved style wins over the default.
- Dashboard: https://developer.rebble.com/dashboard

**Status:** 1.0.0, 1.1.0, 1.1.1 and 1.1.2 are submitted. **1.1.2 is the latest
store release and the app is listed** since 2026-12-03 (`unlisted: false`,
`visible: true`). Fresh installs open red; the 1-bit watches show the red style
as a black window. The store set is 26 red-first screenshots and the listing
description names red as the default.

## Description

The live listing copy, updated 2026-12-03 for 1.1.2 through the dashboard API
(the CLI cannot edit an existing app's description):

> A quiet instrument dial for Pebble. A white dial, a thin black ring, eleven
> ticks and a triangle at 12, plain baton hands, and a date. Drawn entirely
> from vector primitives and the system font: no numerals, no second hand.
>
> Four styles: a dark red date window (the default on colour screens), a black
> one, an inverted black/white face, and the date below the dial. One setting
> in the Pebble app; the watch keeps it.

## Settings page

```
https://damosullivan.github.io/ten-forty/bauhaus/config.html?v=1.1.2
```

The repo is still named `ten-forty`; `/pebble/` is a 404. The page is generated
by `bauhaus/scripts/config-page.js` into `docs/bauhaus/config.html` and
committed. If the page changes, bump the `?v=` in `src/pkjs/index.js`.

## Screenshots

The 1.1.2 set is red-first on the colour platforms. Four styles per colour
platform and three on the 1-bit platforms (red renders black there):

```
screenshots/<platform>_1.1.2_1-red.png           # colour
screenshots/<platform>_1.1.2_2-black.png         # colour
screenshots/<platform>_1.1.2_3-inverted.png      # colour
screenshots/<platform>_1.1.2_4-below.png         # colour

screenshots/<platform>_1.1.2_1-red-fallback.png  # aplite/diorite
screenshots/<platform>_1.1.2_2-inverted.png      # aplite/diorite
screenshots/<platform>_1.1.2_3-below.png         # aplite/diorite
```

26 files, exact display size. The date is pinned to 2027-11-16, a Tuesday, so
the below style reads `TUE 16`. Regenerate with
`scripts/capture-screenshots.sh`; the style id is read from
`build/js/message_keys.json`.

Older `*_1.0.0_*`, `*_1.1.0_*` and `*_1.1.1_*` sets remain for history.

## Name check

There is already a store watchface called **Bauhaus** (an abstract red-disc and
blue-field composition), plus several "Bauhaus Time" variants. This project
keeps the working name deliberately: the launcher and store show a duplicate
name, and the two faces are visually unrelated. If the store rejects it or the
duplicate becomes a problem, **Bauhaus Dial** was the checked fallback.

## Release checklist

History:

- [x] 1.0.0 — name check, build, screenshots, published.
- [x] 1.1.0 — four styles, settings page, 26 screenshots, published.
- [x] 1.1.1 — thicker 2px ring/ticks, 4/3 hands, 3 o'clock tick, listed.
- [x] 1.1.2 — red date became the default; red-first set; description updated.

1.1.2 (current):

- [x] Red date is the fresh-install default in C, JS and the settings page.
- [x] Build 1.1.2.
- [x] Capture the red-first 1.1.2 set.
- [x] `./test/run.sh` (geometry + page drift).
- [x] Push the updated page and check the live URL.
- [x] Publish 1.1.2 listed, replacing the screenshots.
- [x] Update the listing description to name red as the default.
- [x] Fresh-install emulator check: no saved style opens red.
- [ ] Optional real-watch check of the saved-style-vs-default behaviour.

A later release needs a fresh version number; screenshot-only uploads need one
too. Visibility changes do not need a new version.

## 1.1.2 publish command (done)

```sh
pebble publish \
  --pbw build/bauhaus.pbw \
  --release-notes "Red date is the default style; fresh installs open red. Otherwise unchanged from 1.1.1." \
  --replace-screenshots \
  --no-gif-all-platforms \
  --non-interactive \
  --version 1.1.2 \
  --screenshots screenshots/*_1.1.2_*.png
```

**But check the app afterwards.** `pebble-tool` 5.1.2 does not honour
`--is-published`: `publish.py` hardcodes `isPublished: "true"` for releases and
`visible: "true"` when creating an app. Check the dashboard's `unlisted` /
`visible` fields after a publish; `visibility=unlisted` / `visibility=listed`
are the dashboard API fields.

## Store host outage (2026-12-03)

The old `rebble.com` API/dashboard hosts (`appstore-api.rebble.com`,
`developer.rebble.com`) were still failing DNS on 2026-12-03. The new
`appstore-api.rePebble.com` is up: it served the 1.1.1 PBW (verified 75,026
bytes), and the store page, dashboard API, listing and description all work
through it. The store page now uses a relative asset path; that path 404s on
`apps.rePebble.com`, so the website's download link can fail, but the phone
store uses the new API. If an install still fails, use Dev Connection /
`pebble install --cloudpebble`.

The old dashboard UI is still unreachable; the listing and description were
changed through the dashboard API. The GitHub Pages settings page is
independent of the Rebble hosts and was live throughout.

## First publish (done)

```sh
pebble publish \
  --pbw build/bauhaus.pbw \
  --release-notes "First release." \
  --no-gif-all-platforms \
  --non-interactive \
  --name "Bauhaus" \
  --version 1.0.0 \
  --description "<the 1.0.0 paragraph>" \
  --source "https://github.com/damosullivan/ten-forty" \
  --screenshots screenshots/*_1.0.0_*.png
```

The command returned app ID `67423f32b19d41b7b0732c6b`; the UUID is permanent.
