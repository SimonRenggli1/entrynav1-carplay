# entrynav1-carplay: working rules

Goal: wired Apple CarPlay on the BMW first-generation HU_ENTRYNAV (EntryNav1, Magneti Marelli, Tegra, 32-bit ARM
Linux), on the car's own screen, USB port and Apple chip. Target car: 2017 F46 220i Gran Tourer, 8.8" screen,
`RL_EntryNav_Nav_I16293A`. Order of work: wired session, fullscreen picture, sound, Siri, wireless last.

## Hard rules

- Never run an unverified binary on the vehicle, change its firmware, or touch safety-relevant systems.
- Never bypass authentication: no bootrom or secure-boot exploits, no SecurityAccess workarounds, no MFi
  identities other than the unit's own physical Apple chip, no extracted keys or certificates in the repo.
- Nothing is installed on a car before: compatibility verified on a bench unit, a bench test passed, and a written,
  tested recovery procedure (TESTING.md).
- Read-only first: every new probe of a head unit reads only, and says so.
- Every factual statement in the documents is marked VERIFIED (with its source), REPORTED (someone else's
  first-hand claim, with link) or HYPOTHESIS. Do not promote a claim without new evidence.
- Licenses: this repository is GPL-3.0-only. `upstream/entry-carplay` stays an unmodified submodule; changes it
  needs go upstream as patches. Never copy code from the PolyForm Noncommercial projects (NOTICE.md).
- Commits list the repository owner only: no co-author or "generated with" lines.
- The repository is public: no VIN, credentials or other private data.

## Layout

- `upstream/entry-carplay`: the CarPlay core (C99). Its interface is `src/cp.h`; its five `cp_*_evo.c` files are the
  EntryNav2 hardware layer and are not built here.
- `src/en1_hal_mock.c`: the same 40 functions, mocked. A real EntryNav1 layer (`en1_*.c`) replaces it file by file
  once HARDWARE.md has the facts.
- `tests/`: host tests. `make deps test` must pass before every commit; `make arm` must link.

## Documents

RESEARCH.md (sources and the choice of foundation), HARDWARE.md (the unit: facts and open questions), ROADMAP.md
(gates and milestones), TESTING.md (offline tests, bench plan, recovery). Update them in the same commit as the
finding or code they describe.
