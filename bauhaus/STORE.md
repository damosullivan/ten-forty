# Store listing — Bauhaus

## Facts

- **Name:** Bauhaus
- **UUID:** `93c8b851-8d18-4fbf-8050-a6efb9c1023f` (frozen at the 1.0.0 submission)
- **App ID:** `67423f32b19d41b7b0732c6b`
- **App page:** https://apps.rePebble.com/67423f32b19d41b7b0732c6b
- **Version:** 1.1.1 is the latest submitted release
- **Category:** Watchface
- **Platforms:** aplite, basalt, flint, chalk, diorite, emery, gabbro
- **Settings:** one style, four values — black date (0), red date (1, colour
  only), inverted (2), date below (3). The watch stores the choice.
- Dashboard: https://developer.rebble.com/dashboard

**Status:** 1.0.0, 1.1.0 and 1.1.1 are submitted. **1.1.1 is the latest store
release and the app is listed** since 2026-12-03 (`unlisted: false`,
`visible: true`): thicker 2px ring/ticks, 4/3 hands, the restored 3 o'clock
tick, the four styles, the settings page, 26 screenshots, and the “eleven
ticks” description. The old `.com` download host is still DNS-down; see the
outage note below.

## Description

The live listing copy, updated 2026-12-02 (the CLI cannot edit an existing
app's description; this was applied through the dashboard API):

> A quiet instrument dial for Pebble. A white dial, a thin black ring, eleven
> ticks and a triangle at 12, plain baton hands, and a date. Drawn entirely
> from vector primitives and the system font: no numerals, no second hand.
>
> Four styles: a black date window, a dark red one on colour screens, an
> inverted black/white face, and the date below the dial. One setting in the
> Pebble app; the watch keeps it.

## Settings page

```
https://damosullivan.github.io/ten-forty/bauhaus/config.html?v=1.1.1
```

The repo is still named `ten-forty`; `/pebble/` is a 404. The page is generated
by `bauhaus/scripts/config-page.js` into `docs/bauhaus/config.html` and
committed. If the page changes, bump the `?v=` in `src/pkjs/index.js`.

## Screenshots

The 1.1.1 set is four styles per colour platform and three on the 1-bit
platforms (red would duplicate black):

```
screenshots/<platform>_1.1.1_1-black.png
screenshots/<platform>_1.1.1_2-red.png        # colour platforms only
screenshots/<platform>_1.1.1_3-inverted.png
screenshots/<platform>_1.1.1_4-below.png
```

26 files, exact display size. The date is pinned to 2027-11-16, a Tuesday, so
the below style reads `TUE 16`. Regenerate with
`scripts/capture-screenshots.sh`; the style id is read from
`build/js/message_keys.json`.

The `*_1.0.0_*` and `*_1.1.0_*` sets remain for history. The 1.1.1 update
replaces the store screenshots.

## Name check

There is already a store watchface called **Bauhaus** (an abstract red-disc and
blue-field composition), plus several "Bauhaus Time" variants. This project
keeps the working name deliberately: the launcher and store show a duplicate
name, and the two faces are visually unrelated. If the store rejects it or the
duplicate becomes a problem, **Bauhaus Dial** was the checked fallback.

## Release checklist

History:

- [x] 1.0.0 — name check, build, screenshots, published.
- [x] 1.1.0 — four styles, settings page, 26 screenshots, published unlisted.
- [x] 1.1.0 — description updated to the four-style copy.
- [x] 1.1.0 — app set back to `unlisted: true`, `visible: false`.

1.1.1 (current):

- [x] Thicker 2px ring/ticks, 4/3 hands, restored 3 o'clock tick.
- [x] Build 1.1.1.
- [x] Capture the 1.1.1 style set.
- [x] `./test/run.sh` (geometry + page drift).
- [x] Push the updated settings page and check the live URL.
- [x] Publish 1.1.1 unlisted, replacing the screenshots.
- [ ] Install 1.1.1 on the watch and verify the new weight and the 3 tick.
- [x] Flip to **Listed** on 2026-12-03.

A later release needs a fresh version number; screenshot-only uploads need one
too. Visibility changes do not need a new version.

## 1.1.1 publish command (done)

Run from `bauhaus/` after the page is live and the screenshots are captured:

```sh
pebble publish \
  --pbw build/bauhaus.pbw \
  --release-notes "Thicker ring, ticks and hands; the 3 o'clock tick is back outside the date window." \
  --replace-screenshots \
  --no-gif-all-platforms \
  --non-interactive \
  --version 1.1.1 \
  --screenshots screenshots/*_1.1.1_*.png
```

**But check the app afterwards.** `pebble-tool` 5.1.2 does not honour
`--is-published`: `publish.py` hardcodes `isPublished: "true"` for releases and
`visible: "true"` when creating an app. Both earlier releases were therefore
listed until the app was set back to `visibility=unlisted` through the dashboard
API. Always read the dashboard's `unlisted` / `visible` fields after a publish.

## Store host outage (2026-12-03)

The old `rebble.com` API/dashboard hosts (`appstore-api.rebble.com`,
`developer.rebble.com`) were still failing DNS on 2026-12-03. The new
`appstore-api.rePebble.com` is up: it served the 1.1.1 PBW successfully
(verified 75,026 bytes), and the store page, the dashboard API and the listing
change all work through it. The store page now uses a relative asset path;
that path 404s on `apps.rePebble.com`, so the website's download link can fail,
but the phone store uses the new API. If an install still fails, use Dev
Connection / `pebble install --cloudpebble` with the 1.1.1 build.

The old dashboard UI is still unreachable; the listing and description were
changed through the dashboard API. The GitHub Pages settings page is independent
of the Rebble hosts and was live throughout.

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
