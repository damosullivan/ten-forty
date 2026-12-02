# One Hand — exploration

A round dial with a single hand, the minute hand. A window at the tip carries
the minute; a window at the centre carries the hour. It is a design in
progress, not a published face.

![Chalk](screenshots/chalk.png)

## The reading that works

The brief allowed the window at the tip to show either number. The face reads
best with **the minute at the tip and the hour at the centre**:

- The tip sits where the minute hand points, so a tip reading of `45` at nine
  o'clock is where a minute hand belongs. An hour at the tip puts `10` at nine
  o'clock, which reads as ten o'clock — the hand and the number disagree for
  most of the hour.
- The outer, larger window is the minute; the inner, smaller one is the hour.
  That matches the normal hierarchy of a watch, where the minute hand is the
  long one.
- The minute window is also the exact-minute reading; the hand alone gives the
  coarse position, the window removes the guess.

The two rejected readings are in `../shots/one-hand/real/options_*.png`.
`OH_READING` still builds all three.

## Dial treatment

- **Bare.** The purest version, but without a reference the hand has nothing to
  point against; the tip number carries the whole minute reading.
- **Hour markers.** The leading treatment. A tip window at `:45` lands on the
  nine o'clock marker and repeats it as `45`, so the dial and the window agree.
- **Minute markers.** Legible on Gabbro, noisy at Chalk's 180px; sixty 1px
  ticks fight the tip window and the ring.

## Details that were decided by shooting the emulator

- **Windows are 48% of the radius at the tip, 84% of that at the centre.** Equal
  windows made a dumbbell of the hand. The smaller centre window leaves about
  24px of hand at Chalk and makes the minute read first.
- **The hand is tapered**, wide at the hub and narrow at the tip window. A
  parallel baton reads as a stem between two discs.
- **Minutes are zero-padded.** Bare `5` is charming at one o'clock but leaves a
  bare `0` at twelve; `05` and `00` keep the window's weight constant.
- **The dial fills the glass**, with a ~4% margin and a 1px chord-drawn ring.
  The ring is near the bezel on the round screens and defines the dial on the
  rectangular ones.
- **The ring is chords, the hands are scanline-filled quads, and AA is off**,
  for the same 1-bit reasons as Bauhaus.

## Build and shoot

```sh
export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"
pebble build
pebble install --emulator chalk
pebble emu-set-time --emulator chalk --utc 10:45:00
pebble screenshot --no-open --emulator chalk /tmp/one-hand.png
./test/run.sh
```

`scripts/explore.py` rewrites `src/c/variant.h`, rebuilds and loops the
emulator for the comparison sheets in `../shots/one-hand/real/`. Those shots
are design artefacts, not store screenshots; `screenshots/` holds one 1x
Chalk image for this note.
