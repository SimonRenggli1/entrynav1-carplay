# Notices

- This repository's own files (`src/`, `tests/`, `Makefile`, the documents): Copyright (C) 2026 Simon Renggli,
  GPL-3.0-only.
- `upstream/entry-carplay` is a git submodule, unmodified, pinned to commit `6377228`:
  [deathwalker80/entry-carplay](https://github.com/deathwalker80/entry-carplay), GPL-3.0-only, Copyright (C) 2026
  Valentin Radu (`nbt_carplay`) and DeathWalkeR (the EntryEvo port). Its own NOTICE.md applies to it. The mock layer
  links against its `src/cp.h` interface, which is why this repository is GPL-3.0-only too.
- Third-party sources fetched by `make deps` (not stored here): lwIP 2.2.1 (BSD-3-Clause), Monocypher 4.0.2
  (BSD-2-Clause or CC0-1.0), Mbed TLS 3.6.7 (Apache-2.0 or GPL-2.0-or-later).
- The other projects named in RESEARCH.md were read as documentation only; no code of theirs is included. Two of
  them (EntryNav2-Android-Auto, nbt-aacp) are PolyForm Noncommercial and must stay that way: do not copy from them.
- No Apple or BMW software, keys or certificates are included, and none may be added.
