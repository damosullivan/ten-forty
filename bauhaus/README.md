# Bauhaus

A quiet instrument dial for Pebble, built from the watch's own primitives.

<p align="center">
  <img src="images/style-black.png" height="170" alt="Black date">
  <img src="images/style-red.png" height="170" alt="Red date">
  <img src="images/style-inverted.png" height="170" alt="Inverted">
  <img src="images/style-below.png" height="170" alt="Date below">
</p>

A white dial, a thin black ring, eleven ticks and a triangle at 12, plain baton
hands, and a date. No numerals on the dial, no logo, no second hand, no
animation.

## Four styles

One setting, four faces:

- **Black date** — the original face: a black window at 3.
- **Red date** — the same face with the window in dark red. Colour screens only;
  the 1-bit watches fall back to black.
- **Inverted** — black field, white dial and hands, white date window.
- **Date below** — no window; the weekday and day sit under the dial as
  `TUE 16`, and the dial moves up to make room.

Pick one in the Pebble app's settings for the face. The page is hosted on
GitHub Pages: [Bauhaus settings](https://damosullivan.github.io/ten-forty/bauhaus/config.html).
The watch stores the choice and redraws immediately.

## Install

Bauhaus is on the Pebble app store:
[Bauhaus](https://apps.rePebble.com/67423f32b19d41b7b0732c6b).

## Build

```sh
export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"
pebble build
pebble install --emulator basalt
./test/run.sh                        # geometry + settings-page drift
```

Targets aplite, basalt, flint, chalk, diorite, emery and gabbro.

## Read more

- [SPEC.md](SPEC.md) — the design principles and the idea.
- [AGENTS.md](AGENTS.md) — measured geometry, drawing decisions, settings notes.
- [STORE.md](STORE.md) — listing copy and release checks.
- [reference/sheet.png](reference/sheet.png) — the four-variant concept sheet.
