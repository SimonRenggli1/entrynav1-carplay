# Hardware and software of the EntryNav1

Labels as in RESEARCH.md: **VERIFIED**, **REPORTED** (linked first-hand claim), **HYPOTHESIS**. Nothing in this
file has been measured on the target car by this project yet.

## Target car

| | | |
|---|---|---|
| Car | BMW 220i Gran Tourer F46, 2017 | owner's statement |
| Head unit | HU_ENTRYNAV, first generation, with navigation | owner's statement |
| Screen | original 8.8" | owner's statement; resolution HYPOTHESIS 1280x480 |
| Software | `RL_EntryNav_Nav_I16293A` | owner's statement (iDrive version screen) |
| Map | Road Map EUROPE WEST Route 2021-1, `401201.3.411` | owner's statement |

The "Route" map family and the `RL_EntryNav_Nav_` software name match the EntryNav1 in
[#68](https://github.com/JayJay3071/nbt-android-auto/issues/68) (ROUTE; EntryNav2 uses WAY). Still to read from the
car, read-only over ENET with standard diagnostics: HWEL, BTLD, SWFL, CAFD numbers and versions, to place it
against the units below.

## Units others have described (REPORTED)

| | F31 10/2015 | F11 2016 | F30 2014 retrofit |
|---|---|---|---|
| Variant | navigation, "NAV ECE", label "EN1" | basic, no navigation | basic media, "EN2/MED" |
| BMW part no. | 9399436 | | 65126821151 |
| HWEL | 000019FA 004.002.001 | 000019F7 004.002.001 | HW 004.003.003 |
| BTLD | 00001ABA 110.003.005 | 00001ABA 130.026.001 | |
| SWFL | 00002250 family | 00002466 130.026.001 | MV/TV 130.006.007 |
| CAFD | 00000DED 003.015.007 | 00000DED 003.015.041 | |
| Maker | Magneti Marelli, Slovakia | | Magneti Marelli, FCC ID RX2EN2 |
| Other | NVIDIA MAC prefix, DHCP client, no open TCP port | software name `TEGRA_R19064A`, diagnostic address 0x63 | FCC filing: Cortex-A9, USB, H.264, Apple authentication design |

Sources: [#68](https://github.com/JayJay3071/nbt-android-auto/issues/68),
[#90](https://github.com/JayJay3071/nbt-android-auto/issues/90),
[EntryNav2-CarPlay #15](https://github.com/oguzkarcan/EntryNav2-CarPlay/issues/15).

## Architecture as far as known

| Layer | Statement | Label |
|---|---|---|
| SoC | NVIDIA Tegra, ARM Cortex-A9 | REPORTED (MAC prefix, software name, FCC note) |
| Tegra generation | Tegra 2 (a former architect's profile says Tegra II) or Tegra 3 | REPORTED / open |
| OS | Linux, 32-bit ARM user space | REPORTED (binaries in `UPD07041`) |
| Apple support | `libBMWiAP`, `libApple_plugin` in `UPD07041`: the unit speaks iAP to iPods and iPhones over USB | REPORTED |
| Apple authentication chip | Present on the board | HYPOTHESIS (digital iPod audio over USB normally needs one; FCC design note) |
| Network | ENET: DHCP client, firewall drops everything | REPORTED on two units |
| Diagnostics | UDS over HSFZ through the gateway; read access to identification works | REPORTED |
| Vehicle bus | MOST or its absence, audio amplifier path, controller path | unknown |
| HMI | framework, layer management, how a third program could get the screen | unknown |
| Factory CarPlay | none on this generation | VERIFIED by absence in every source; the option never existed for it |

## What the CarPlay core needs, and what to find

Each row is one function group of `upstream/entry-carplay/src/cp.h`, mocked today in `src/en1_hal_mock.c`.

| Need | Question for the EntryNav1 | How to answer without risk |
|---|---|---|
| Run a program as root | Is there any supported way at all | RESEARCH.md, "Legitimate ways forward"; gate G1 |
| Build target | Hard or soft float, glibc version, kernel version | ELF headers and symbol versions of binaries in the public update packages (offline) |
| USB host, usbfs | Is `/sys/bus/usb` and usbfs available; which port is the user port; does a udev rule or the iAP daemon force the iPhone's configuration (as `99-ipod.rules` did on EntryNav2) | Update package contents (rules, daemon names); then a read-only listing on the bench unit |
| Apple chip | Bus, address, version (2.0B, 2.0C or 3.0), who else uses it | Board photo of a bench unit (chip marking); strings of `libBMWiAP`; then the core's read-only `--i2c-probe` on the bench unit |
| H.264 to the screen | Which decoder API the unit ships; profile and level limits; how to get a layer above the HMI and give it back | Library names in the update packages; then a 4 s test clip on the bench unit (upstream has one in `assets/`) |
| Sound | ALSA or another audio stack; how the car is told to route the entertainment source; microphone path | Config files in the update packages; bench with a speaker |
| iDrive controller, keys | Where controller events arrive (bus daemon, input device) | Read-only observation on the bench unit |
| Screen geometry | Pixels and millimetres of the 8.8" panel | Read from the unit; millimetres by ruler |
| Coexistence | The unit's own iPod mode on the same port; reversing camera and warnings must always win the screen | Bench, then the checks in TESTING.md |

## Open questions, in the order they unblock work

1. HWEL/BTLD/SWFL of the target car (read-only, on the car, standard tools).
2. Float ABI, glibc and kernel versions (offline, update packages).
3. Is there an Apple authentication chip, which version (bench unit, board photo).
4. A supported way to run code on a bench unit (gate G1).
5. Tegra 2 or 3; decoder interface and limits.
6. Audio routing, controller input, screen layering.

A row moves from HYPOTHESIS to VERIFIED only with the evidence (file name and hash, photo, or log) added under
`docs/evidence/` and linked here.
