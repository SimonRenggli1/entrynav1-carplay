# Roadmap

Gates are conditions, not dates. Work past a gate does not start before the gate is met and written down in
HARDWARE.md with evidence.

## Done

- [x] Analysis of the eight reference projects and three discussions; foundation chosen (RESEARCH.md).
- [x] M0, offline prototype: entry-carplay's core, unchanged, linked for 32-bit ARM Linux against a mock of the
  40 hardware functions (`make arm`); host tests of the mock layer, the NCM/lwIP link and the screen geometry
  (`make test`).
- [ ] CI: the workflow is written, not pushed; upstream's Linux-only tests and `make check` have not run yet.

## Next, all possible without a head unit

- [ ] M1, update-package survey (offline, read-only): ELF class, float ABI, glibc and kernel versions, library
  list, udev rules, anything naming the Apple chip or a video decoder. Result: HARDWARE.md rows 2 and parts of 3, 5;
  the Makefile's `TARGET` and `MCPU` confirmed or corrected.
- [ ] M2, session replay test: record one wired session's USB traffic on a PC (the core runs on any Linux PC with
  an Apple chip board, or against upstream's captures if the authors share them) and replay it into the core with
  the mock layer, checking access units and audio frames out. This turns the mock from a link check into an
  end-to-end regression test.
- [ ] M3, read the target car's identification (HWEL, BTLD, SWFL, CAFD), read-only, parked.

## Gate G1: a legitimate way to run code on a bench unit

Met when a program can be started and stopped on a bench EntryNav1 by a method that defeats no authentication or
secure boot, with a tested way back to the original state. Without G1 the project ends here as documentation.

- [ ] M4, bench unit of the same hardware number as the car, powered on a desk; board photos; the Apple chip
  question answered.
- [ ] M5, read-only probes on the bench unit: USB tree, I2C buses (`--i2c-probe`), audio devices, display stack,
  controller events. Each probe reads only.

## Gate G2: the three feasibility facts

Met when, on the bench: the Apple chip answers with its certificate; a test clip plays on the screen and the screen
is given back; an iPhone stays in the CarPlay USB configuration.

- [ ] M6, wired session on the bench: `en1_usb`/chip settings, pairing, iAP2, authentication, AirPlay up, video
  dumped to a file (`--dump`), no screen yet.
- [ ] M7, fullscreen picture: `en1_display.c` replaces the display mock; correct size in pixels and millimetres;
  the unit's own screen back on demand and on every warning.
- [ ] M8, controller and keys: `en1_knob.c`.
- [ ] M9, sound: `en1_audio.c`, media first, then prompts.
- [ ] M10, Siri and calls: microphone path, steering-wheel voice button.

## Gate G3: before the car

All of TESTING.md's bench list passed on the bench unit over repeated cold starts; an installer that backs up
everything it changes and an uninstaller, both tested on the bench; a written recovery procedure tested once from
a deliberately broken install on the bench.

- [ ] M11, first install in the car, parked, with the recovery kit at hand.
- [ ] M12, wireless CarPlay: only if the unit has usable Wi-Fi and Bluetooth hardware (the retrofit unit in
  EntryNav2-CarPlay #15 has Wi-Fi removed). Last, and possibly never.

## Not planned

Root by bootrom or secure-boot exploit; firmware changes; any MFi identity other than the unit's own chip; an
external box.
