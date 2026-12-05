# Store listing — Toddler Time

## Facts

- **Name:** Toddler Time
- **UUID:** `ce084203-5afa-4ba3-a2b7-79358a174bd3` (frozen 2026-12-02)
- **App ID:** `ced42b718bcc4091916004ba`
- **App page:** https://apps.rePebble.com/ced42b718bcc4091916004ba
- **Version:** 0.1.2 (latest, 2026-12-05); 0.1.1 was 2026-12-03, 0.1.0 the
  first unlisted release
- **Category:** Watchface
- **Platforms:** aplite, basalt, flint, chalk, diorite, emery, gabbro
- **Settings:** one **Stage** — half hours, quarters (pies), quarters
  (written fractions), ten minutes, five minutes. The watch stores the choice.
- **Source:** https://github.com/damosullivan/ten-forty
- Dashboard: https://developer.rebble.com/dashboard

**Status:** **0.1.2** is the latest **Listed** release (2026-12-05); 0.1.1 was
2026-12-03 and 0.1.0 the first build (2026-12-02). The app is `visible: true`,
`unlisted: false`; it appears in the store search and browsing.

## Description

> A first clock for a child. The hour is big; the minutes are a fraction, above
> the hour for “to” and below it for “past”. Five stages grow from half hours
> to five minutes, so the face moves at her pace. Double-tap the watch for a
> random time to ask about; the whole face inverts so a glance can’t mistake
> the question for the real time. One setting in the Pebble app; the watch
> keeps it.

`pebble publish` cannot edit an existing app's description; edit it in the
dashboard if the copy changes.

## Settings page

```
https://damosullivan.github.io/ten-forty/toddler-time/config.html?v=3
```

The repo is still named `ten-forty`; `/pebble/` is a 404. The page is generated
by `scripts/config-page.js` into `docs/toddler-time/config.html` and committed.
If the page changes, bump the `?v=` in `src/pkjs/index.js`.

## Screenshots

Six Basalt poses at exact display size (144×168, no `--scale`):

```
screenshots/basalt_0.1.0_three-o-clock.png
screenshots/basalt_0.1.0_quarter-past-pie.png
screenshots/basalt_0.1.0_half-past.png
screenshots/basalt_0.1.0_quarter-to.png
screenshots/basalt_0.1.0_ten-to.png
screenshots/basalt_0.1.0_five-past.png
```

The unlisted test uploads the Basalt set only. The other platforms build and
pass the host layout tests; capture their sets before a public release.

`images/quiz.png` is the 2× inverted-quiz image for the README, not a store
screenshot.

## Name check

A store search for “Toddler Time” returned no exact match. There are similarly
named faces (“It’s Time”, “TamaTime”, “TotoroTime”), but none use the name. If
the store rejects it, **First Clock** is the fallback.

## Release checklist

- [x] Build 0.1.0.
- [x] `./test/run.sh` (stage grammar, geometry, config-page drift).
- [x] Six Basalt screenshots.
- [x] Settings page live at the URL above.
- [x] Publish **Unlisted** on 2026-12-02.
- [x] Confirm `unlisted: true`, `visible: false`.
- [x] Rebuild 0.1.1 and re-publish on 2026-12-03 (store host).
- [x] Publish **0.1.2** on 2026-12-05 (stage 2's :45 reads quarter to).
- [ ] Install on the Time Steel; verify the five stages, the settings page and
      the double-tap quiz.
- [x] Flip to **Listed** on 2026-12-03 (the hardware test is still the next
      step).

A later release needs a fresh version number; screenshot-only uploads need one
too. Visibility changes do not need a new version.

## Publish command

Run from `toddler-time/` after the page is live and the screenshots are
captured:

```sh
pebble publish \
  --pbw build/toddler-time.pbw \
  --release-notes "First unlisted build: five stages from half hours to five minutes, a double-tap quiz, and an inverted quiz screen." \
  --no-gif-all-platforms \
  --non-interactive \
  --name "Toddler Time" \
  --version 0.1.0 \
  --description "A first clock for a child. The hour is big; the minutes are a fraction, above the hour for 'to' and below it for 'past'. Five stages grow from half hours to five minutes. Double-tap for a random time to ask about; the face inverts so the question is never mistaken for the real time. One setting in the Pebble app." \
  --source "https://github.com/damosullivan/ten-forty" \
  --screenshots screenshots/*.png
```

No `--is-published`.

## 0.1.1 re-publish (done)

0.1.1 is the same face, rebuilt for the current store host and uploaded with
the new API base:

```sh
pebble publish \
  --api-base https://appstore-api.rePebble.com \
  --pbw build/toddler-time.pbw \
  --release-notes "0.1.1: same face; rebuilt for the current store host. If the store download fails, use Dev Connection / Cloudpebble." \
  --replace-screenshots \
  --no-gif-all-platforms \
  --non-interactive \
  --version 0.1.1 \
  --screenshots screenshots/basalt_0.1.0_quarter-to.png \
                screenshots/basalt_0.1.0_half-past.png \
                screenshots/basalt_0.1.0_three-o-clock.png \
                screenshots/basalt_0.1.0_quarter-past-pie.png \
                screenshots/basalt_0.1.0_ten-to.png \
                screenshots/basalt_0.1.0_five-past.png
```

The screenshots are the 0.1.0 visuals, reused because the face did not change;
the explicit order puts the quarter-to first as the cover. The store page now
shows 0.1.1, but its PBW field still names the old `appstore-api.rebble.com`
host. The new `appstore-api.rePebble.com` serves the same asset; the store link
is a server-side field and cannot be changed by a release. Use Cloudpebble
until the old host recovers.

The release notes were corrected through the dashboard API after the upload so
they do not claim the store download is fixed.

**But check the app afterwards.** `pebble-tool` 5.1.2 does not honour
`--is-published`: `publish.py` hardcodes `isPublished: "true"` for releases and
`visible: "true"` when creating an app. Always read the dashboard's `unlisted`
/ `visible` fields after a publish and set them back with the dashboard API if
the app is visible.

## 0.1.2 (done, 2026-12-05)

Stage 2's :45 now names the next hour with a quarter pie above it instead of
the three-quarter pie under the clock hour. The old rebble.com host had
recovered, so the default API base worked:

```sh
pebble publish \
  --pbw build/toddler-time.pbw \
  --release-notes "0.1.2: stage 2's 3:45 now reads quarter to the next hour - a quarter pie above 4 - instead of the three-quarter pie under 3. No pie on the face exceeds half." \
  --replace-screenshots \
  --no-gif-all-platforms \
  --is-published \
  --non-interactive \
  --version 0.1.2 \
  --screenshots screenshots/basalt_0.1.0_quarter-to.png \
                screenshots/basalt_0.1.0_half-past.png \
                screenshots/basalt_0.1.0_three-o-clock.png \
                screenshots/basalt_0.1.0_quarter-past-pie.png \
                screenshots/basalt_0.1.0_ten-to.png \
                screenshots/basalt_0.1.0_five-past.png
```

The screenshots are reused again: none of the six poses showed the old
¾ reading (quarter-past-pie is the unchanged ¼-below pose). Verified after
upload: `visible: true`, `unlisted: false`, 0.1.2 live on all seven platforms.

## Setting visibility

The dashboard uses an HttpOnly session cookie; the CLI's Bearer token is not
enough for `/api/dashboard/...`. Exchange the CLI's Firebase ID token for a
cookie, then PATCH the app:

```sh
TOKEN=$(python3 -c "import json;print(json.load(open('$HOME/.local/share/pebble-sdk/oauth_firebase/firebase_oauth_storage.json'))['id_token'])")
curl -s -c /tmp/pebble-cookies -X POST -H 'Content-Type: application/json' \
  -d "{\"idToken\":\"$TOKEN\"}" \
  https://appstore-api.repebble.com/api/auth/firebase/session

curl -s -b /tmp/pebble-cookies -X PATCH \
  --form-string "visibility=listed" \
  https://appstore-api.repebble.com/api/dashboard/apps/ced42b718bcc4091916004ba
```

Use `listed` to make it public, `unlisted` to hide it from search, and
`hidden` to take it down. The 0.1.1 listing is `listed`: `visible: true`,
`unlisted: false`. Then `GET /api/dashboard/apps/<id>` to verify.

Use `--form-string` for text fields containing `;`: curl's
`-F` treats the rest of the value after a semicolon as form parameters and
truncates it. The description was restored this way after the first PATCH.

The dashboard itself is at https://appstore-api.rebble.com/dashboard; the app
edit page is `/dashboard/apps/<id>/edit`.

## Store host outage (recovered)

The old `rebble.com` API/dashboard hosts had a DNS outage on 2026-12-02. The
new `appstore-api.rePebble.com` was up through the outage, but the store
page's PBW field still names the old `appstore-api.rebble.com` host, so a
store install failed until DNS recovered. **It had recovered by 2026-12-05**:
the 0.1.2 publish went through the default `https://appstore-api.repebble.com`
base with no `--api-base` override and store installs should work again.
