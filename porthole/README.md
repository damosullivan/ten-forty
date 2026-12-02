# Porthole

Two round windows on an empty screen. There are no hands and no dial: the hour
window rides an invisible inner ellipse at the hour hand's angle, the minute
window rides an outer one at the minute hand's angle, and each window carries
its own number, knocked out in white.

<p align="center">
  <img src="images/basalt.png" height="170" alt="Porthole on basalt">
  <img src="images/chalk.png" height="170" alt="Porthole on chalk">
  <img src="images/emery.png" height="170" alt="Porthole on emery">
  <img src="images/gabbro.png" height="170" alt="Porthole on gabbro">
</p>

The position is the hand; the number makes it exact. At 2:45 the `45` sits where
the minute hand would point and the `2` where the hour hand would, so the face
reads as a clock at a glance and as a digital time on the second look. Nothing
else is on the screen.

Everything is drawn with two filled circles and the system font. That makes the
1-bit screens (aplite, diorite) as good as the colour ones.

## Build

```sh
export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"
pebble build
pebble install --emulator basalt
```

Targets aplite, basalt, flint, chalk, diorite, emery and gabbro.

## Read more

- [SPEC.md](SPEC.md) — the idea, the rules and what was rejected.
- [AGENTS.md](AGENTS.md) — measured geometry, drawing decisions, platform notes.

Porthole is a prototype at 0.1.0 and has not been submitted to the store.
