# Security & Electrical Safety Policy

## Electrical Safety & Metrology Warning

**OpenOSC-MemeDMM is an experimental community UI modification built on top of [OpenOSC](https://github.com/bve/OpenOSC).**

- **Never use** meme-mode screens for live high-voltage safety verification, CAT-rated electrical compliance checks, or certified metrology.
- Although V3 and V4 enforce a non-negotiable safety rule (automatically forcing a high-contrast white `#FFFFFF` `LIVE:` numeric reading with `AC`/`DC` indicator whenever `|V| >= 36 V`, `|I| >= 5 A` on 10A, `|I| >= 400 mA` on mA, or `OL`, even in Mode 1 Pure Comedy), **always press `▼` (DOWN) to switch to Mode 2 (Normal Pro DMM) for real diagnostic measurements**.
- **Disconnect all test leads from live circuits** before connecting USB-C, flashing firmware, or switching between Recovery and Application modes. Connecting USB alters the instrument's grounding/isolation path.
- **Verify probe jack placement (`10A` vs `mA` vs `V/Ω`)** before every measurement, and **fully discharge capacitors** before measuring capacitance.
- **Do NOT cross-flash models**: ZT-706S (`0x37303653`, Recovery key `O706EF91`) and ZT-703S (`0x37303353`, Recovery key `OSC7EF91`) have different hardware definitions and pinouts.
- **No warranty — flash at your own risk.** Keep a copy of your official stock `.ZTK` firmware on hand; you can return to stock at any time by holding `F1 + Power` and copying the official `.ZTK` to the factory USB drive.

## Licensing & No-OEM-Binaries Policy

- This project is derived from **[bve/OpenOSC](https://github.com/bve/OpenOSC)** (commit `8c4070a9204c662a9cbd4d21b8dc157310266bdf`) and is distributed under the **GNU General Public License v3.0 (GPL-3.0)**.
- **No ZOYI OEM stock firmware binaries or proprietary closed-source packages are hosted or distributed in this repository or its Releases.** The `OpenOSC-Recovery-*.ZTK` files are open-source OpenOSC Recovery builds packaged in the standard update container format.
- Full corresponding source is provided via the upstream OpenOSC commit (`8c4070a9`) together with `patches/openosc-v4.patch`, `src/`, and `scripts/` in this repository.

## Reporting Safety or Security Issues

If you discover any defect that could suppress hazardous voltage/current readouts, mis-scale SI units (e.g., `mA` vs `A`), corrupt flash partitions, or interfere with stock recovery, please open a GitHub Issue immediately with reproduction details and hardware model (`ZT-706S` or `ZT-703S`).
