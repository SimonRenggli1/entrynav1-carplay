# entrynav1-carplay

Research and an offline prototype toward wired Apple CarPlay on the BMW **first-generation HU_ENTRYNAV**
(EntryNav1, Magneti Marelli) using the car's own screen, USB port and Apple authentication chip.

**Status: research. Nothing here runs on a head unit, and nothing here should be installed on one.** There is no
known safe way to run code on an EntryNav1 yet ([ROADMAP.md](ROADMAP.md), gate G1).

What exists today:

- [RESEARCH.md](RESEARCH.md): analysis of eight related projects and three discussions, and why
  [deathwalker80/entry-carplay](https://github.com/deathwalker80/entry-carplay) is the foundation.
- [HARDWARE.md](HARDWARE.md): what is known about the EntryNav1, each fact marked verified, reported or hypothesis.
- [ROADMAP.md](ROADMAP.md), [TESTING.md](TESTING.md): the gated plan and the bench-test rules.
- `src/en1_hal_mock.c`: a mock of the 40 hardware functions the CarPlay core needs, so the unchanged core builds as
  a 32-bit ARM Linux program and its parts are tested with no head unit.

```
git clone --recursive https://github.com/SimonRenggli1/entrynav1-carplay && cd entrynav1-carplay
pip install ziglang     # the cross compiler upstream uses
make deps test          # host tests, macOS or Linux
make arm                # build/arm/en1_carplay_mock
```

License: GPL-3.0-only ([LICENSE](LICENSE), [NOTICE.md](NOTICE.md)). Not affiliated with BMW or Apple.
