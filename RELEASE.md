# Osirus 1024 P4 for MPC · v1.0.1-sdk.1

**Missing the Osirus controls or BANKS tab?** The first SDK ZIP used the wrong folder name. If you already installed it, save your project and rename only the folder inside `VST2 Plugins` from `sd88m2-nocolorsleft - VST - Osirus 1024` to **`sd88me - VST - Osirus 1024 P4`**. Restart the MPC and open Osirus on a fresh track. Your ROM and banks stay in place. If the destination already exists, back up both folders before proceeding and keep only one P4 installation active.

Download **Osirus-1024-mpc-sdk.zip** for the installable instrument. The GitHub source archives are for developers. The plugin metadata retains version 1.0.1 and the tested P4 ID `OsP4`.

**You need a compatible ARM64 MPC and your own Virus firmware.** Copy only `sd88me - VST - Osirus 1024 P4` next to `INSTALL.txt` to `VST2 Plugins`, add your firmware to `VST/osirus/roms/` and optionally place your SysEx banks in `VST/osirus/banks/`. Select **Osirus 1024 P4** after restarting or rescanning. Back up existing installations first. [Full instructions](https://github.com/mkissing/osirus_mpc_optimized/blob/v1.0.1-sdk.1-fix1/README.md)

## SDK packaging update

The ARM64 module is byte-for-byte identical to v1.0.1-p4. The corrected folder name matches the manufacturer and plugin name used for skin lookup. Hardware confirmation of the corrected UI is pending.

When upgrading from the original non-SDK P4 ZIP, move your old P4 folder outside scanned directories. Copy your own ROMs, banks and favourites.dat from the old `osirus/` into the new `VST/osirus/`. Keep only one P4 installation active.

## P4 features

- Browse up to 1,024 banks including ROM banks, with up to 128 patches per file.
- Allocate JIT block metadata in groups of 256 entries as needed. Keep the direct DSP function table contiguous and defer the interpreter cache until first use.
- Share compatible bank data between instances in the same process and reuse 378 identical skin images.
- Preserve the current patch when opening FX2 delay controls. Follow host tempo for delay and arpeggiator timing.
- Monitor buffer underruns, DSP load, sampled core changes, minimum reserve and peak processing time on PLAY.

## Validation and limitations

A user reported four simultaneous instances plus a sample-based drum kit on an MPC Key 37 G2 with a Virus C ROM at 100% DSP clock. The MPC showed 6–8% CPU and 30% RAM with no observed dropouts. Virus A and B have not been verified on this hardware for P4.

In a separate local test on an ARM64 Linux VM with four virtual CPUs, the offline host played two notes per instance for about 15 seconds at 44.1 kHz, 128 frames per block and 120 BPM. It used 600 synthetic user banks and a private Virus C ROM. Each stage also included idle and release periods.

| Instances | Process RSS during playback | Process CPU, 100% per core | Buffer underruns |
|---:|---:|---:|---:|
| 4 | 239.8 MiB | 88.1% | 0 |
| 6 | 345.5 MiB | 99.6% | 0 |
| 8 | 455.2 MiB | 114.0% | 0 |

Six and eight instances were tested only in the VM. These short runs establish no device polyphony limit. The VM did not grant elevated thread priority. In the shorter P3/P4 comparison, four-instance RSS fell from 422.4 to 237.7 MiB. CPU results varied.

The bank boundary, JIT cache, 43 menu targets and P4 tempo checks at 90/120/90 BPM passed. Earlier builds occasionally exceeded the 5 ms delay tolerance on the first 90 BPM measurement. The generic SDK validator flags the missing 32-bit file and reports 49 inherited layout warnings. Only ARM64 is supported.

## Source and credits

[Corresponding P4 source](https://github.com/mkissing/osirus_mpc_optimized/tree/v1.0.1-sdk.1-fix1) · [Build instructions](https://github.com/mkissing/osirus_mpc_optimized/blob/v1.0.1-sdk.1-fix1/BUILD.md) · [GPL-3.0-only](https://github.com/mkissing/osirus_mpc_optimized/blob/v1.0.1-sdk.1-fix1/LICENSE)

Thanks to sd88me, The Usual Suspects, the DSP56300 contributors, Charles Vestal, Emre Babus and the MPC developer community. No ROM, bank dumps or samples are distributed. See [credits](https://github.com/mkissing/osirus_mpc_optimized/blob/v1.0.1-sdk.1-fix1/CREDITS.md) for additional licenses.
