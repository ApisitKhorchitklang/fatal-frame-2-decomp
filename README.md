# Fatal Frame II decompilation

A matching decompilation of *Fatal Frame II: Crimson Butterfly* (PS2, US, SLUS-20766), with the long-term goal of a native PS Vita port.

No game files are in this repository. You need your own copy of the game.

## Status

- The executable is split into 491 source files and 7,805 functions, named from the game's own debug info (`.mdebug`).
- The build reassembles everything from disassembly and matches the original executable byte for byte.
- No functions are decompiled to C yet.

## Build (Linux)

1. Install the [decompals PS2 binutils](https://github.com/decompals/binutils-mips-ps2-decompals/releases) (v0.10) and put them on `PATH`.
2. `python3 -m venv .venv && .venv/bin/pip install -r requirements.txt`
3. Copy `SLUS_207.66` from your disc into the repo root. Its SHA-1 must be `2a1db0660a0d3dff2aa1c68eeb1b4b192887707f`.
4. `python3 tools/gen_config.py SLUS_207.66 config/us` (only needed if you change the generator)
5. `.venv/bin/python -m splat split config/us/ff2.us.yaml`
6. `python3 tools/build.py`. It prints `OK` when the output matches.

## Credits

The project layout and `include/macro.inc` follow [Himuro](https://github.com/Mikompilation/Himuro), the Fatal Frame 1 decompilation (MIT).
