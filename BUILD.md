# Building Osirus 1024 P4

The source archive contains the emulator, adapter, SDK headers, build scripts, skin inputs and two preset selectors. The build requires no ROM. Use a fresh checkout of tag `v1.0.1-sdk.1-fix1`.

## Native ARM64 Linux

The release was built on Debian 12 AArch64 with GCC 12.2, CMake, Ninja, GNU binutils and Bash. Use Python 3.10 or later with Pillow for packaging. The release skin was generated with Pillow 13.0.0 on macOS. You can package on another system by copying `build/osirus.so` to the same path in a checkout of this tag.

```sh
sudo apt-get install build-essential cmake ninja-build python3 python3-venv
./build-p4.sh
python3 -m venv build/venv
build/venv/bin/python -m pip install Pillow
build/venv/bin/python package-p4.py
(cd build && sha256sum -c SHA256SUMS.txt)
```

The build uses four jobs by default. Set `JOBS=2` on a memory-constrained builder. The module targets Cortex-A76 and exports VSTPluginMain. The SDK ZIP and SHA256SUMS.txt are written under `build/`. Packaging regenerates the interface from the checked-in page art, layout and parameter definitions. The archive uses an explicit input list and creates empty ROM and bank directories. Never package your installed plugin folder.

The MPC uses the exact manufacturer and plugin name for skin lookup. The package script derives the folder from plugin.json. Keep these fields in sync with the compiled module. The SDK ZIP uses plugin.json and version.xml. The legacy catalog templates mpc-plugin.json and plugin-meta.xml are excluded. For a packaging-only release, run `python3 tests/check_package.py build/Osirus-1024-mpc-sdk.zip --release` to enforce the original P4 binary hash.

## Checks

The build runs the sparse-cache tests and a synthetic MIDI bank test that exercises the first 64 banks, later page boundaries, bank 1,024 and rejection of bank 1,025. Packaging checks the 43 popup mappings and referenced images.

For optional playback tests, run `./build-p4.sh --host-test`. Use a private, disposable fixture directory outside the checkout containing `VST/osirus/roms/` with your own compatible Virus C ROM and optionally `VST/osirus/banks/` with test banks. The fixture path refers to the directory above VST. The fixture follows the SDK ZIP layout.

```sh
export MPC_PLUGIN_FOLDER=/absolute/path/to/fixture
build/host-test --multi
build/host-test --clock
```

The multi-instance test opens up to eight instances and measures four, six and eight in sequence. It reports process RSS and CPU under Linux and checks the raw underrun counters and audio output. The clock test checks the arpeggiator and delay at 90, 120 and 90 BPM. Its optional preset round-trip requires local preset0.chunk and preset1.chunk files at the fixture root. Without them it uses INIT. The historical default test mode requires additional legacy fixtures.

## Source and compatibility

The hardware-tested module has SHA-256 `1bdb2a789c9dbc54975b52ba3a2c11e03bfc907affbefbf52d258488070e7022`. A clean rebuild from the public inputs produced that same hash. Toolchain changes can change the binary. Keep the P4 UID, parameter order and metadata in sync when rebuilding. For a separate experimental plugin, choose a distinct ID and regenerate its preset wrappers.
