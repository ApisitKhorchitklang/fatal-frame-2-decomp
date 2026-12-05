# Fatal Frame II decompilation

A matching decompilation of *Fatal Frame II: Crimson Butterfly* (PS2, US, SLUS-20766), with the long-term goal of a native PS Vita port.

No game files are in this repository. You need your own copy of the game.

## Status

- The executable is split into 491 source files and 7,805 functions, named from the game's own debug info (`.mdebug`).
- The build reassembles everything from disassembly and matches the original executable byte for byte.
- Code and data are split per object file. The objects come from `.mdebug` (a `.c` file plus the headers compiled into it), and data ownership comes from its statics and globals, plus code references for unnamed read-only data.
- Decompiled to C so far: 51 files in `src/game` (192 functions). The full build with them matches the original.
- Compiler: Sony's ee-gcc 2.96, with the game's `.c` files compiled as C++ (`-x c++ -O2 -G8`), assembled with its own `ee-as`.

## Build (Linux)

1. Install the [decompals PS2 binutils](https://github.com/decompals/binutils-mips-ps2-decompals/releases) (v0.10) and put them on `PATH`.
2. Run `tools/download_compiler.sh` to get the compiler (needs 32-bit libraries, see the script).
3. `python3 -m venv .venv && .venv/bin/pip install -r requirements.txt`
4. Copy `SLUS_207.66` from your disc into the repo root. Its SHA-1 must be `2a1db0660a0d3dff2aa1c68eeb1b4b192887707f`.
5. `python3 tools/gen_config.py SLUS_207.66 config/us` (re-run after adding a new `.c` file under `src/`)
6. `.venv/bin/python -m splat split config/us/ff2.us.yaml`
7. `python3 tools/build.py`. It prints `OK` when the output matches.

## Decompiling a file

1. Write `src/game/<Name>.c` for one of the `asm/us/game/<Name>.s` files.
2. `tools/dev/check.sh game/<Name>` compares it with the original quickly. Differences in relocation values and a trailing `nop` are expected.
3. `tools/dev/try_variants.py game/<Name> <function> <file>` tries several versions of one function (separated by `----` lines) and keeps the closest.
4. Re-run steps 5 to 7 of the build. The file counts as done only when `tools/build.py` prints `OK`.

A C file always provides its own `.rodata` (strings, jump tables). If it also defines its data, say so near the top with `/* owns: data sdata sbss bss */` (only the sections it defines), as `src/game/mim_dat.c` does.

Notes: the game's `.c` files are C++, so functions get C++ names unless they are inside `extern "C"`. A call at the end of a function becomes a tail call only when its value is returned.

## Credits

The project layout and `include/macro.inc` follow [Himuro](https://github.com/Mikompilation/Himuro), the Fatal Frame 1 decompilation (MIT).
