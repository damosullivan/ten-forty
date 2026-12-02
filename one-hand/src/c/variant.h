/* Build-time switches for the One Hand exploration.
 *
 * The leading direction is the last line of each block: minute at the tip,
 * hour at the centre, hour markers, a tapered hand and zero-padded minutes.
 */
#pragma once

/* 0 = bare dial, 1 = hour markers, 2 = minute markers */
#define OH_MARKERS 1

/* 1 = hour in the tip window only (pivot dot at the centre)
 * 2 = hour at the tip, minute in a centre window
 * 3 = minute at the tip, hour in a centre window */
#define OH_READING 3

/* Window sizes as a percentage of the dial radius, and the centre window as a
 * percentage of the tip window. 48/84 keeps the tip window dominant and
 * leaves 24px of hand between them on Chalk. */
#define OH_TIP_PCT 48
#define OH_HUB_PCT 84

/* 0 = parallel-sided hand, 1 = tapered from the hub to the tip window */
#define OH_TAPER 1

/* 1 = minutes are zero-padded ("05"), 0 = bare ("5") */
#define OH_PAD_MINUTES 1
