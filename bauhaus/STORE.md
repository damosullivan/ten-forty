# Store listing — Bauhaus

## Facts

- **Name:** Bauhaus
- **UUID:** `93c8b851-8d18-4fbf-8050-a6efb9c1023f` (frozen at submission)
- **App ID:** `67423f32b19d41b7b0732c6b`
- **App page:** https://apps.rePebble.com/67423f32b19d41b7b0732c6b
- **Version:** 1.0.0, submitted unlisted 2026-12-02
- **Category:** Watchface
- **Platforms:** aplite, basalt, flint, chalk, diorite, emery, gabbro
- **No settings, no phone JS.**
- **Status:** unlisted; install from the store link on the watch, verify, then
  flip it to Listed in the dashboard.
- Dashboard: https://developer.rebble.com/dashboard

## Description

> A quiet instrument dial for Pebble. A white dial, a thin black ring, ten
> ticks and a triangle at 12, plain baton hands and a black date window at 3.
> Drawn entirely from vector primitives and the system font: no numerals, no
> second hand, no settings. Works on every Pebble, including the 1-bit screens.

## Screenshots

Two per platform, exact display size, unframed:

```
screenshots/aplite_1.0.0_1-ten-ten.png
screenshots/aplite_1.0.0_2-four-forty-five.png
... and the same pair for basalt, flint, chalk, diorite, emery, gabbro
```

Filenames start with the platform, as `pebble publish --non-interactive`
requires. `scripts/capture-screenshots.sh` regenerates the set with the date
pinned to 2026-11-16.

## Name check

There is already a store watchface called **Bauhaus** (an abstract red-disc and
blue-field composition), plus several "Bauhaus Time" variants. This project
keeps the working name deliberately: the launcher and store will show a
duplicate name, and the two faces are visually unrelated. If the store rejects
it or the duplicate becomes a problem, **Bauhaus Dial** was the checked
fallback and no exact listing used it.

## Release checklist

- [x] Check the name on the store.
- [x] Bump `version` to 1.0.0.
- [x] `pebble build`.
- [x] `./scripts/capture-screenshots.sh`, exact size.
- [x] Publish **Unlisted** on 2026-12-02.
- [ ] Install from the store on the watch, verify on real hardware.
- [ ] Flip to **Listed**.

Dropping to listed does not need a new version; the dashboard controls
visibility. A later release does need a fresh version number, and screenshot
changes use a fresh version too.

## First publish (already done)

```sh
pebble publish \
  --pbw build/bauhaus.pbw \
  --release-notes "First release." \
  --no-gif-all-platforms \
  --non-interactive \
  --name "Bauhaus" \
  --version 1.0.0 \
  --description "<the paragraph above>" \
  --source "https://github.com/damosullivan/ten-forty" \
  --screenshots screenshots/*_1.0.0_*.png
```

No `--is-published` means the release is created unlisted. The command returned
app ID `67423f32b19d41b7b0732c6b`; the UUID is now permanent.

Later releases:

```sh
pebble publish \
  --pbw build/bauhaus.pbw \
  --release-notes "..." \
  --replace-screenshots \
  --no-gif-all-platforms \
  --is-published \
  --non-interactive \
  --screenshots screenshots/*_<version>_*.png
```
