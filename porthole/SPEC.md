# Porthole — watch face spec

Working name: **Porthole**. A time face with no dial, no hands and almost
nothing on the screen.

## The idea

Two round windows on a white field. The hour window rides an invisible inner
ellipse at the hour hand's angle. The minute window rides an outer ellipse at
the minute hand's angle. Each window carries its own number, knocked out in
white. Nothing else is drawn.

The first sketch had the windows on a drawn dial, between a ring and a chapter
of ticks. It read as a watch with two bubbles on it. The windows alone are
enough: the position is the hand and the number is the value, so the dial was
doing no work the windows weren't already doing. Removing it is the whole
point.

## Principles

- **The field is empty.** No ring, no ticks, no numbers on a dial, no logo,
  no date. If an element is not one of the two windows, it does not go on the
  screen.
- **Two ways to read, one glance.** The angle is the analogue reading; the
  digits are the exact one. Neither is decoration.
- **The reach is the hand.** The hour window sits on a shorter orbit than the
  minute window, exactly as the hour hand is shorter. That is also what keeps
  them apart when both angles meet at 12:00.
- **The glass is the dial.** The orbit hugs the visible area: an ellipse on the
  tall screens, a circle where the screen is square. A window never crosses
  the edge or the Quick View line.
- **Honest materials.** Two filled circles and the system font. No bitmaps, no
  custom typeface, no colour.

## The face

Reference is a 144x168 screen.

- **Minute window:** 34px across, orbit 52x64 from the centre, two Gothic 18
  bold digits.
- **Hour window:** 28px across, orbit 45% of the minute's, one or two Gothic
  18 bold digits, 12-hour, no leading zero.
- **Margin:** 3px from the window's edge to the glass.
- **Everything else:** nothing.

The sizes grow with the screen and stop where the type stops growing (Gothic
24). The full table is in [AGENTS.md](AGENTS.md).

## Behaviour

- Redrawn once a minute, `MINUTE_UNIT` only. The minute window jumps 6°; the
  hour window moves in half-degree steps.
- No second hand, no animation, no transitions.
- No settings, no phone-side JavaScript. One correct face.

## Platform

- Targets aplite, basalt, flint, chalk, diorite, emery, gabbro. Two circles and
  the system font are all it needs, so the 1-bit screens are first class.
- Rectangular screens get a tall ellipse; square screens get a circle.
- Quick View: the windows keep their size while the height allows it, then
  shrink together. The inner orbit is clamped so the two can never touch.

## Rejected, or for later

- **A drawn dial.** Ring, ticks and a 12 mark behind the windows. Rejected: it
  turned the windows into an ornament on a watch face instead of the face
  itself.
- **The windows on the chapter ring** (straddling the ring, half outside the
  dial). Distinctive, but on the 144-wide screens a window at 9 o'clock hangs
  1px from the glass and the 12 mark is covered every hour.
- **A path around the screen edge** instead of a circle. Two progress meters
  walking a rounded rectangle. It loses the analogue reading, and the windows
  bunch up whenever the hour and minute are near the same fraction. Kept in
  `shots/` as a mock only.
- **White windows with a 1px rim** instead of solid black. Airy, but the rim is
  ragged at 1-bit and the number loses contrast. Solid wins.
- **A centre dot.** Might anchor the composition; not needed.

## Open questions

- 12-hour vs 24-hour. The dial is a 12-hour thing, so 12. A setting would
  break the no-settings rule for one preference.
- Which window is which, for a first-time wearer. Size and reach say it; a
  reversed (white) hour window would say it louder. Not yet.
- The name. "Porthole" describes the windows; check the store before
  submitting.
