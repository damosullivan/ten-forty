# Toddler Time — a first clock

The hour big, the minutes as a fraction. Five stages round the time to a
landmark, so the face grows from “three o’clock” to the whole clock.

![Basalt](images/basalt.png)

## The idea

A three-year-old knows the hour but not “thirty-seven”. This face never asks
her to read one. The big number is the hour you say; the small mark is how far
from it, **above** for “to” and **below** for “past”. Nothing means exactly on
the hour.

- `3` alone → three o’clock
- `3` with `1/2` below → half past three
- `3` with `1/4` below → quarter past three
- `1/4` above `4` → quarter to four
- `20` above `4` → twenty to four
- `4` with `20` below → twenty past four

The offset is always 5, 10, 15, 20, 25 or 30. Across the whole ladder the only
minutes the face shows are **5, 10, 20 and 25**, and 15 and 30 stay fractions.
The new numbers she meets are just 11, 12, 20 and 25.

## The five stages

| Stage | Readings per hour | Mark | Example |
|---|---|---|---|
| 1 · Half hours | 2 | pie | `3` with a half-pie below |
| 2 · Quarters, pies | 4 | pie | `3` with a quarter-pie below; quarter-pie above `4` |
| 3 · Quarters, written fractions | 4 | written fraction | `1/4` above `4` |
| 4 · Ten minutes | 6 | written fraction + numbers | `20` above `4` |
| 5 · Five minutes | 12 | written fraction + numbers | `25` above `4` |

Stages 1–2 keep the current hour and show how much of it has gone. Stage 3 is
the leap to the spoken hour, where the same quarter moves above the next hour.
The settings page is on the phone; the watch owns the value.

## The quiz

![Quiz mode](images/quiz.png)

**Double-tap the watch** and it shows a random reading at the current stage.
Ask “what’s this time telling us?” It holds for 45 seconds, then returns to the
real time; a single tap dismisses it early. The random reading is a real
landmark at the stage she is on, and never the time already on screen.

The whole face **inverts** — white ink on black — so a glance cannot mistake
the question for the real time. It adds no border, badge or word; the layout
and the reading are unchanged, only the ink and paper swap. The inversion also
works on the round and 1-bit screens, where a frame would not.

There is no touchscreen involved: the Pebble’s accelerometer detects the two
knocks through the firmware’s tap service. It is event-driven and low-power, so
the face still wakes once a minute.

## Build

```sh
export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"
pebble build
pebble install --emulator basalt
pebble emu-set-time --emulator basalt --utc 15:45:00
./test/run.sh
```

Set the stage from the emulator:

```sh
pebble send-app-message --emulator basalt --int 10000=2   # 0..4
```

Settings page (GitHub Pages):
https://damosullivan.github.io/ten-forty/toddler-time/config.html

## Design notes

- [SPEC.md](SPEC.md) — the grammar, the stages and the layout.
- [AGENTS.md](AGENTS.md) — the cold-start notes, measurements and gotchas.

The screen is a bundled Roboto Bold at 63px on the 144px screens (72/88/100 on
Chalk/Emery/Gabbro). The system font tops out at 49px, which was too soft for
this face. Roboto is Apache 2.0; the licence is in
`resources/fonts/LICENSE.txt`.

Version **0.1.1**, published **listed** on 2026-12-03 (0.1.0 was the first
build); the first real-watch test is next.
[Store page](https://apps.rePebble.com/ced42b718bcc4091916004ba). The UUID
`ce084203-5afa-4ba3-a2b7-79358a174bd3` is now frozen; the next release needs a
fresh version.
