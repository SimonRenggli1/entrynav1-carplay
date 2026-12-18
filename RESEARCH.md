# Research

Snapshot: 19 December 2026. Labels: **VERIFIED** (read in source or measured here, source given), **REPORTED**
(someone's first-hand claim, linked, not reproduced), **HYPOTHESIS**.

## Conclusion

1. **Foundation: [deathwalker80/entry-carplay](https://github.com/deathwalker80/entry-carplay)** (GPL-3.0-only, C99).
   It is the only project here that is at once wired, Linux on 32-bit ARM, self-contained (no head-unit CarPlay
   software needed), authenticated by the unit's own Apple chip, and proven in a car.
2. **The software is not the blocker.** 9,279 lines of its core build unchanged for ARM Linux; only 4,020 lines
   (five `cp_*_evo.c` files) are EntryNav2 hardware code, behind 40 functions. VERIFIED here: `make arm` links the
   core against a mock of those 40 functions.
3. **The blocker is access.** Nobody has reported a shell, a filesystem dump or a board teardown of an EntryNav1.
   The one root path proposed in the discussions is a bootrom exploit that defeats secure boot; this project does
   not use it (CLAUDE.md, hard rules). Until a legitimate way to run code on a *bench* unit exists, no EntryNav1
   hardware layer can be written or tested, and nothing goes near the car.
4. Three facts decide feasibility and are all unknown: does the unit have an Apple authentication chip that user
   code can reach; can user code put H.264 on the screen; can the USB port stay in host mode with the iPhone in a
   CarPlay configuration. HARDWARE.md lists how each can be answered.

## The three discussions

| Thread | What it adds |
|---|---|
| [nbt-android-auto #68](https://github.com/JayJay3071/nbt-android-auto/issues/68) (F30 05/2015, `RL_EntryNav_Nav_F14421A`, ROUTE map) | REPORTED: EntryNav1 is Linux on NVIDIA Tegra, 32-bit ARM binaries in BMW update `UPD07041`, which also contains `libBMWiAP` and `libApple_plugin`. SSH port 22 over ENET timed out. A former EntryNav architect's profile names Tegra II. |
| [nbt-android-auto #90](https://github.com/JayJay3071/nbt-android-auto/issues/90) (F11 2016, no navigation, HWEL `19F7`, SWFL `2466` 130.026.001) | REPORTED: software name `TEGRA_R19064A`. Ports 22/23 refused. An unverified third-party SGBD names "Linux debug facilities activation" jobs; one status request answered `7F 31 13`; the activation job was not sent. `UPD07052` holds no full image or partition map. A second poster (F31 10/2015, HWEL `19FA`, label "EN1", Magneti Marelli, Slovakia): the unit's interface has an NVIDIA MAC prefix, takes a DHCP lease, and a full TCP scan found no open port. That poster proposes the Tegra bootrom recovery-mode exploit as the root path. |
| [EntryNav2-CarPlay #15](https://github.com/oguzkarcan/EntryNav2-CarPlay/issues/15) (F30 2014 retrofit, Marelli "EN2/MED", FCC ID RX2EN2) | REPORTED: the FCC filing describes Cortex-A9, USB, H.264 and an Apple authentication design; whether the fitted variant has the chip is unverified. `UPD07044` has signed SWIP/FIS records. The EntryNav2-CarPlay maintainer closed it: different hardware, OS and HMI, a port of that project is out of scope. |

Read together: units differ (navigation `19FA` vs basic `19F7`, software branches 110.x vs 130.x), so a finding on
one is a hypothesis for another. The network is closed on every unit tried. Nothing in these threads is a
first-hand look inside the software of a running unit.

## The eight repositories

| Repository | License | Platform | Use for this project |
|---|---|---|---|
| **entry-carplay** (deathwalker80) | GPL-3.0-only | EntryNav2, Linux ARMv7, C99 | **Foundation.** Port of `nbt_carplay` from QNX. Own USB (usbfs), usbmux, lockdown + TLS, iAP2, CDC NCM + lwIP, AirPlay, all in user space. Third-party code fetched at fixed versions with checksums. Host tests. |
| Entrynav2-wired-carplay-no-wifi-port (zukica) | see its LICENSE | EntryNav2 X1 F48 | The best field report: the road from a locked-down unit to a session, with the two blockers named (below). Six patches, offered upstream. |
| EntryNav2-CarPlay (oguzkarcan) | GPL-3.0-or-later | EntryNav2, C++ | Wired and wireless, protocol code derived from LIVI, 40 host test binaries, a read-only "car visit" probe kit, installer with backups and uninstall. A model for process (probe kit, reversible install); its HMI and platform layers are EntryNav2 only. GPL-3.0-or-later code can be used in a GPL-3.0-only project. |
| EntryNav2-Android-Auto (Jiraiya43) | PolyForm Noncommercial 1.0.0 | EntryNav2 | Documentation of the EntryNav2 platform (`docs/ARCHITECTURE.md`, `docs/USB.md`). **Do not copy code**: not GPL-compatible. |
| nbt-android-auto (JayJay3071) | mixed: PolyForm NC, with Valentin Radu's parts GPL-3.0 | NBT, QNX x86 | Origin of `nbt_carplay` (`src/carplay/`, GPL-3.0-only), which entry-carplay ports. Hosts the EntryNav1 threads. |
| nbt-aacp (valinet) | PolyForm NC + GPL-3.0 parts | NBT, QNX x86 | Upstream of the above; many feature branches (GPS, wireless) worth reading when those milestones come. |
| LIVI (f-io) | GPL-3.0-or-later with additional terms (NOTICE, CLA) | generic Linux / Android, Rust | A clean second implementation of iAP2, the Apple chip registers (`native/crates/iap2-mfi`) and usbmux. Reference for protocol questions; Rust needs a std toolchain for an old glibc target, so not the base. |
| bmw-cic-carplay (dommett) | documentation only | CIC, QNX | A status page for another project. That project expects the user to supply an MFi identity as files; this project never does that. |

No repository contains anything about the inside of an EntryNav1 (searched for EntryNav1, HU_ENTRYNAV, Marelli,
Tegra: only credits and the closing remark above).

## What entry-carplay needs from a head unit (VERIFIED in its source)

| Need | How it does it on EntryNav2 | Source |
|---|---|---|
| USB | Host mode. usbfs ioctls on `/sys/bus/usb/devices`; a vendor request asks the iPhone for a configuration with the multiplexor and CDC NCM. No kernel driver, no gadget mode. | `src/cp_usb_linux.c` |
| Not losing the configuration | The unit's `99-ipod.rules` udev rule pushed the iPhone back to configuration 2; `--udev-hold` bind-mounts a copy without those lines. Needs root. | `src/entry_carplay.c`, zukica's write-up step 5 |
| Apple authentication | The unit's physical chip over `/dev/i2c-N` (EntryNav2: bus 0, address 0x10). Write the register number, wait, read with retries (the chip sleeps). Shared with the unit's own iAP daemon. Nothing else is ever used. | `src/cp_acp.c` |
| Network to the phone | CDC NCM in user space with lwIP: no kernel network driver needed. | `src/cp_ncm.c`, `src/cp_net_lwip.c` |
| Crypto | Monocypher and Mbed TLS, statically linked. | `Makefile`, `tools/prepare_deps.py` |
| Picture | H.264 access units to the unit's own decoder library (`libxsvideo`) and a layer manager, loaded with `dlopen`. | `src/cp_display_evo.c` |
| Sound | The unit's ALSA devices by name, and the car's audio route asked for over vMOST. | `src/cp_alsa_evo.c`, `src/cp_source_evo.c` |
| Controller, touch | vMOST messages for the iDrive controller; UDP datagrams for the touchscreen. | `src/cp_knob_evo.c`, `src/cp_touch_evo.c` |
| C library | glibc 2.15 symbols at most, hard float, dynamic. | `Makefile` (`TARGET`) |

Lines: core 9,279 (portable or plain Linux); EntryNav2 layer 4,020. Everything in the right-hand "how" column for
picture, sound, controller and touch has to be found again on the EntryNav1; none of it can be assumed.

## EntryNav1 against EntryNav2

| | EntryNav2 (VERIFIED in the repos above) | EntryNav1 |
|---|---|---|
| Maker, SoC | Alpine, TI Jacinto6 | Magneti Marelli, NVIDIA Tegra (2 or 3 not settled) REPORTED |
| OS | Linux 3.12.25, BusyBox, udev 206 | Linux, 32-bit ARM REPORTED; kernel, libc, float ABI unknown |
| Root access | Root SSH over ENET after a known unlock | None known. All ports closed REPORTED |
| Apple chip | MFi 2.0C, i2c-0, 0x10 | Unknown. Apple libraries in an update and an FCC design note suggest one HYPOTHESIS |
| Factory CarPlay | Present (wireless only) | None |
| Video | `libxsvideo` + DRM/omap + layer manager | Unknown. Tegra's own decoder stack HYPOTHESIS |
| Audio, input | ALSA names from `asound.conf`, vMOST | Unknown |
| 8.8" screen | 1280x480 | Unknown, 1280x480 HYPOTHESIS |

## Risks specific to the Tegra (HYPOTHESIS, from general knowledge, to be checked)

- A Tegra 2 has no NEON and a limited H.264 decoder (profile and level limits). CarPlay's stream profile is logged
  by the core (`cp_screen.c`, "H.264 profile"); whether the unit's decoder takes it is an early bench test. The
  ARM build here is made without NEON for that reason.
- If the unit's userland is soft-float (`gnueabi`), the build target changes; one read of any ELF header from an
  update package settles it.

## Legitimate ways forward for access

In the order of cost; each is read-only or on a bench unit owned for the purpose, never the car:

1. **Offline reading of BMW's public update packages** (`UPD07041`, `UPD07044`, `UPD07052`) for ELF headers,
   library names and symbols: float ABI, glibc version, the iAP and Apple plugin interfaces, hints of an I2C chip.
   Reading only; signatures are not touched.
2. **A bench unit** (a used HU_ENTRYNAV of the same hardware number, powered on a desk with an emulator for
   wake-up): board photos, chip markings (is there an Apple coprocessor), a passive look at any labelled debug
   header. Observation only.
3. **Vendor-provided debug facilities**: the diagnostic jobs named in #90, only if their definition and access
   requirements are confirmed from a trustworthy source, only on the bench unit, and only if they need no
   circumvention of SecurityAccess.
4. Ask the people in the three threads and the upstream authors; publish findings there.

If none of these yields a supported way to run code, the honest result of this project is the documentation, and
the port stops at gate G1.
