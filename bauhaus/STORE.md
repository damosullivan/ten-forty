# Store listing — Bauhaus

## Facts

- **Name:** Bauhaus
- **UUID:** `93c8b851-8d18-4fbf-8050-a6efb9c1023f` (frozen at the 1.0.0 submission)
- **App ID:** `67423f32b19d41b7b0732c6b`
- **App page:** https://apps.rePebble.com/67423f32b19d41b7b0732c6b
- **Version:** 1.1.0 built; 1.0.0 is the only submitted release
- **Category:** Watchface
- **Platforms:** aplite, basalt, flint, chalk, diorite, emery, gabbro
- **Settings:** one style, four values — black date (0), red date (1, colour
  only), inverted (2), date below (3). Use the settings page; the watch stores
  the choice.
- Dashboard: https://developer.rebble.com/dashboard

**Status:** 1.0.0 and 1.1.0 are both submitted. **1.1.0 is the latest release
and the app is unlisted** (`unlisted: true`, `visible: false`). The listing
description was updated on **2026-12-02** with the four-style copy. The direct
app page still resolves for installation; the store search hides it.

## Description

Use this for the 1.1.0 listing (the CLI cannot edit an existing app's
description; update it in the dashboard):

> A quiet instrument dial for Pebble. A white dial, a thin black ring, ten
> ticks and a triangle at 12, plain baton hands, and a date. Drawn entirely
> from vector primitives and the system font: no numerals, no second hand.
>
> Four styles: a black date window, a dark red one on colour screens, an
> inverted black/white face, and the date below the dial. One setting in the
> Pebble app; the watch keeps it.

The 1.0.0 description (still live until the dashboard is updated) is the
previous paragraph without the styles.

## Settings page

```
https://damosullivan.github.io/ten-forty/bauhaus/config.html?v=1.1.0
```

The repo is still named `ten-forty`; `/pebble/` is a 404. The page is generated
by `bauhaus/scripts/config-page.js` into `docs/bauhaus/config.html` and committed.
If the page changes, bump the `?v=` in `src/pkjs/index.js`.

## Screenshots

The 1.1.0 set is four styles per colour platform and three on the 1-bit
platforms (red would duplicate black):

```
screenshots/<platform>_1.1.0_1-black.png
screenshots/<platform>_1.1.0_2-red.png        # colour platforms only
screenshots/<platform>_1.1.0_3-inverted.png
screenshots/<platform>_1.1.0_4-below.png
```

26 files in total, exact display size. The date is pinned to 2027-11-16, a
Tuesday, so the below style reads `TUE 16`. Regenerate with
`scripts/capture-screenshots.sh`; the style id is read from
`build/js/message_keys.json`.

The old `*_1.0.0_*` screenshots remain for history; the update replaces them.

## Name check

There is already a store watchface called **Bauhaus** (an abstract red-disc and
blue-field composition), plus several "Bauhaus Time" variants. This project
keeps the working name deliberately: the launcher and store show a duplicate
name, and the two faces are visually unrelated. If the store rejects it or the
duplicate becomes a problem, **Bauhaus Dial** was the checked fallback.

## Release checklist

First release (done):

- [x] Check the name.
- [x] Build 1.0.0.
- [x] Capture the two-pose set.
- [x] Publish **Unlisted** on 2026-12-02.

1.1.0 update:

- [x] Add the four styles and the settings page.
- [x] Build 1.1.0.
- [x] Capture the style set.
- [x] `./test/run.sh` (geometry + page drift).
- [x] Push `docs/bauhaus/config.html` and check the live URL.
- [x] Publish 1.1.0 unlisted, replacing the screenshots.
- [x] Update the listing description to the four-style copy.
- [ ] Install from the store on the watch; verify the styles and the settings
      page on real hardware.
- [ ] Flip to **Listed**.

A later release needs a fresh version number; screenshot-only uploads need one
too. Visibility changes do not need a new version.

## 1.1.0 publish command

Run from `bauhaus/` after the page is live and the screenshots are captured:

```sh
pebble publish \
  --pbw build/bauhaus.pbw \
  --release-notes "Four dial styles: black date, red date, inverted, and the date below the dial. One settings page." \
  --replace-screenshots \
  --no-gif-all-platforms \
  --non-interactive \
  --version 1.1.0 \
  --screenshots screenshots/*_1.1.0_*.png
```

No `--is-published`: the release is created unlisted, like 1.0.0.

**But check the app afterwards.** `pebble-tool` 5.1.2 does not honour
`--is-published`: `publish.py` hardcodes `isPublished: "true"` for releases and
`visible: "true"` when creating an app. Both Bauhaus releases were therefore
listed on 2026-12-02 until the app was set back to `visibility=unlisted` through
the dashboard API (`unlisted: true`, `visible: false`). Always read the
dashboard's `unlisted` / `visible` fields after a publish.

## Store host outage (2026-12-02)

The old `rebble.com` API/dashboard hosts (`appstore-api.rebble.com`,
`developer.rebble.com`) had a DNS outage on 2026-12-02. The new
`appstore-api.rePebble.com` was up and the store page and dashboard API worked
through it. The store page's PBW link still points at the old `.com` host, so a
store install may fail until the DNS recovers. For a real-watch check, use Dev
Connection / `pebble install --cloudpebble` with the 1.1.0 build instead.

The GitHub Pages settings page is independent of the Rebble hosts and was live
throughout.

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
