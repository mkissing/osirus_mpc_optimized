# Osirus MPC Optimized

**Osirus 1024 P4** is an open-source instrument for **64-bit ARM MPC standalone hardware**. It runs Access Virus A, B or C firmware through the DSP56300 emulator.

P4 uses less RAM when running multiple instances and supports up to 1,024 banks. **MPC clock sync** now keeps the arpeggiator and tempo-synced delay in time with your project, even when you change the tempo. **Touchscreen fixes** let you open the FX2 delay menu and change the delay division without switching presets or resetting the rest of the sound.

[Download the P4 plugin](https://github.com/mkissing/osirus_mpc_optimized/releases/download/v1.0.1-sdk.1/Osirus-1024-mpc-sdk.zip) · [Release notes](RELEASE.md) · [Build from source](BUILD.md) · [Credits](CREDITS.md)

**Bring your own compatible firmware.** The download contains no Virus ROM, factory sound dumps, personal banks or samples. The two starter presets select programs from your ROM. This is an independent community fork of [sd88me/mpc-vst-osirus](https://github.com/sd88me/mpc-vst-osirus) built on [gearmulator](https://github.com/dsp56300/gearmulator) by The Usual Suspects.

**Missing the Osirus controls or BANKS tab?** The first SDK ZIP used the wrong folder name. If you already installed it, save your project and rename only the folder inside `VST2 Plugins` from `sd88m2-nocolorsleft - VST - Osirus 1024` to **`sd88me - VST - Osirus 1024 P4`**. Restart the MPC and open Osirus on a fresh track. Your ROM and banks stay in place. If the destination already exists, back up both folders before proceeding and keep only one P4 installation active.

## Install on your MPC

1. Use a compatible ARM64 MPC with external plugin support enabled. P4 was tested on an MPC Key 37 G2 with a Virus C ROM. There is no 32-bit ARM build.
2. Download **Osirus-1024-mpc-sdk.zip** under [Releases](https://github.com/mkissing/osirus_mpc_optimized/releases). Extract it. Copy the entire `sd88me - VST - Osirus 1024 P4` folder next to `INSTALL.txt` into `VST2 Plugins` on your MPC drive. Keep the folder name and avoid an extra directory level.
3. Put your own firmware in the plugin's `VST/osirus/roms/` folder. For Virus B or C use the flash image (`.bin`). For Virus A use the OS update and matching presets together (`.mid`). Create the folder if your extractor skipped it.
4. Optionally add compatible Virus single-patch SysEx banks (`.mid` or `.syx`) to `VST/osirus/banks/`. A normal MIDI sequence contains no patches.
5. Restart the MPC or rescan plugins. Add **Osirus 1024 P4** to a plugin track. On **PLAY**, check the ROM and start with **DSP CLOCK at 100%**. If the ROM is missing, check the path shown on PLAY.

```text
VST2 Plugins/
└── sd88me - VST - Osirus 1024 P4/
    ├── Plugin Skins/
    ├── Presets/
    ├── VST/
    │   ├── osirus-arm64.so
    │   └── osirus/
    │       ├── roms/
    │       └── banks/
    └── plugin.json  (keep the other metadata files too)
```

**Upgrading from the original non-SDK P4 ZIP** — Back up projects and the old plugin folder. Move the old P4 folder outside scanned directories. Copy your existing `osirus/roms/`, `osirus/banks/` and optional `osirus/favourites.dat` into the new `VST/osirus/` folder. Check a project copy before saving. P4 uses the ID `OsP4` and can coexist with the original and P3. Keep older builds for projects that reference them. An existing P4 installation has the same ID. Avoid installing two copies of P4.

## Playing and troubleshooting

- **BANKS** shows 12 banks per page. The 1,024 total includes ROM banks. Each file can contribute up to 128 compatible patches. Keep filenames stable to preserve the bank order.
- **FX2** lets you change the delay division. **DSP CLOCK** controls emulator speed. The MPC transport supplies musical tempo.
- **PLAY** shows a compact status line. For example, `D0 28% C2M6 R256T346` means zero plugin buffer underruns, 28% DSP-thread CPU relative to one core, last sampled core 2, six observed core changes, a minimum of 256 frames remaining and a maximum processing time of 346 µs for a DSP block. A trailing `+` indicates a capped display value. The CPU value differs from the MPC system meter.
- If you hear crackles, check the dropout count and levels. Try fewer simultaneous instances or reduce patch volume. A zero counter cannot rule out clipping or a missed deadline elsewhere in the host.

## Measurements

One MPC Key 37 G2 project ran four instances plus a sample-based drum kit at 100% DSP clock. The device reported **6–8% CPU, 30% RAM and no observed dropouts**. These are whole-project readings. Your results will depend on the patches, other tracks and hardware.

In a separate ARM64 Linux comparison, four instances playing two notes each used **237.7 MiB** of process RSS with P4 versus **422.4 MiB** with P3, a reduction of about **44%**. The host test does not load the MPC interface or the drum kit. See [test conditions and limitations](RELEASE.md).

## License and support

The combined project is distributed under the **GNU General Public License v3.0 only** ([GPL-3.0-only](LICENSE)), without warranty. See [credits and third-party notices](CREDITS.md). Firmware and commercial sound libraries are outside this license. Access, Virus, Akai and MPC belong to their respective owners. This fork is independent of those manufacturers.

[Report an issue](https://github.com/mkissing/osirus_mpc_optimized/issues) with your MPC model, OS version, ROM model, plugin version, PLAY diagnostics and steps to reproduce. Please keep ROMs, private presets and project files out of issues.
