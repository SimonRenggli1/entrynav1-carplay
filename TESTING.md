# Testing

## Offline tests (today)

| Command | Where | What it proves |
|---|---|---|
| `make test` | macOS or Linux | `tests/test_hal_mock.c`: the mock hardware layer behaves as the core expects (display counts access units only while open; the sound output paces the core; the microphone gives silence; the car grants or refuses audio routes). Upstream's NCM <-> lwIP test: 2 MB echoed over TCP and UDP through the user-space network link. Upstream's screen geometry test. |
| `make arm` | macOS or Linux, needs `pip install ziglang` | The unchanged core plus the mock layer links as a 32-bit ARM Linux program: the 40 mocked functions are the whole hardware boundary. |
| `make check` | Linux (needs `readelf`) | The ARM program needs no glibc symbol newer than 2.15. |
| `make -C upstream/entry-carplay test` | Linux | Upstream's full host tests, including USB descriptor parsing and the Apple chip's retry logic against a faked I2C device. |

A CI workflow that runs all four on every push is written (`.github/workflows/ci.yml`) but not in the repository
yet (the push needs a token with the `workflow` scope); it has never run.

Last local run, 19 December 2026, macOS: `make test` passed (`test_hal_mock: ok`, `NCM TEST OK`,
`panel: all passed`); `make arm` produced an `ELF 32-bit LSB executable, ARM, EABI5, interpreter
/lib/ld-linux-armhf.so.3`. `make check` and upstream's Linux-only tests have **not** been run locally; they have
not run anywhere yet.

Not tested anywhere yet: the ARM program has never been executed (no emulator here, no unit), and no test drives a
whole CarPlay session through the mock layer (ROADMAP M2).

## Rules for any hardware test

1. Bench unit first, always. The car is not a test bench.
2. Every probe is read-only until a specific write has been reviewed, has a stated purpose and has an undo.
3. Before changing anything on a unit: a copy of every file to be changed, its hash, and the tested steps that put
   it back.
4. Nothing persistent in early tests: run from RAM or removable storage, so that a power cycle restores the unit.
5. No firmware flashing, no coding changes, no diagnostic write jobs as part of testing.
6. Stable supply: bench power supply with a current limit; in the car a battery charger, parked, engine off.
7. Log everything (the core's log, `--pcap`, `--dump`) and keep the logs with the commit they came from.
8. One change per test run.

## Bench setup (for gate G1 onward)

- A used HU_ENTRYNAV with the same hardware number (HWEL) as the car, its screen and controller, a speaker on the
  audio output, a way to wake it (bench emulator or gateway), a current-limited 12 V supply.
- An iPhone used for testing only, and a known-good data cable.
- A photo record of the board before anything is connected.

## Bench test list (gate G3)

Each line passes on at least ten cold starts in a row before it counts.

| # | Test | Pass |
|---|---|---|
| 1 | Unit boots with the program present but no iPhone | Boot time and behaviour unchanged; the unit's own USB media and iPod mode work |
| 2 | Program killed at random points (`kill -9`) | Screen, sound and iPod mode return to the unit within seconds, no reboot needed |
| 3 | iPhone plugged in | Session up; the chip answers; no error from the unit's own Apple daemon |
| 4 | Picture | Full screen, correct aspect and size; the unit's own menus one action away |
| 5 | Warnings and reversing camera (simulated on the bench) | Always win the screen immediately; CarPlay returns only afterwards |
| 6 | Controller and keys | Reach CarPlay only while it is shown; the unit's own keys keep working |
| 7 | Sound | Media and prompts audible; the radio returns when the session ends |
| 8 | Unplug and replug, ten times, also mid-stream | No hang, no leftover state, the unit's iPod mode works after each unplug |
| 9 | Power cut during a session | Next boot is clean |
| 10 | Uninstall | Every changed file identical (by hash) to its backup; the unit behaves as before |
| 11 | Recovery drill | From a deliberately broken install, the written procedure restores the unit |
| 12 | Four-hour soak | No growth in memory, no thermal or audio fault |

## Recovery procedure

Cannot be written before gate G1 shows how the unit is accessed. Requirements it must meet: it works when the
program or the HMI does not start; it needs only tools already on hand; it was tested once on the bench (test 11);
a printed copy is in the car for the first install. No install happens without it.

## In the car (after G3)

Parked, charger connected, phone-free test of every item above that applies, then a week with the installer's
autostart off (started by hand) before autostart is enabled. Never operate tests while driving.
