# Pebble

Watch faces for Pebble. One repo, shared tooling, one face per directory.

<p align="center">
  <img src="ten-forty/images/basalt.png" height="150" alt="Ten Forty">
  <img src="bauhaus/images/basalt.png" height="150" alt="Bauhaus">
  <img src="porthole/images/basalt.png" height="150" alt="Porthole">
  <img src="toddler-time/images/basalt.png" height="150" alt="Toddler Time">
</p>

- **[Ten Forty](ten-forty/)** — the time, spelled in three stacked words.
  [Store](https://apps.repebble.com/719f27f4b48048d080225d6b) ·
  [Build and settings](ten-forty/DEVELOPING.md) ·
  [Design notes](ten-forty/AGENTS.md)
- **[Bauhaus](bauhaus/)** — a quiet instrument dial built from the watch's own
  primitives. Four styles, red date by default, and one settings page.
  [Store](https://apps.rePebble.com/67423f32b19d41b7b0732c6b) ·
  [Build](bauhaus/README.md) · [Spec](bauhaus/SPEC.md) ·
  [Design notes](bauhaus/AGENTS.md) · [Store copy](bauhaus/STORE.md).
- **[Porthole](porthole/)** — two round windows on an empty screen; the hour
  and the minute ride invisible orbits like hands. Prototype, unpublished.
  [Build](porthole/README.md) · [Spec](porthole/SPEC.md) ·
  [Design notes](porthole/AGENTS.md).
- **[Toddler Time](toddler-time/)** — the hour big, the minutes as a fraction;
  five stages that grow with a child, and a double-tap quiz. Unlisted
  prototype.
  [Store](https://apps.rePebble.com/ced42b718bcc4091916004ba) ·
  [Build](toddler-time/README.md) · [Spec](toddler-time/SPEC.md) ·
  [Design notes](toddler-time/AGENTS.md).

## Build

```sh
export PATH="$HOME/.local/share/uv/tools/pebble-tool/bin:$PATH"

./scripts/build-all.sh          # every face that has a wscript
cd ten-forty && pebble build    # or one at a time
```

Each face is a self-contained Pebble project with its own `package.json`,
`wscript`, UUID, version and store listing. The repo root only holds the shared
notes, tooling and the GitHub Pages tree.

Publishing, store rules and the platform gotchas are in [AGENTS.md](AGENTS.md).
