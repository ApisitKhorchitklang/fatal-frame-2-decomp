# Fatal Frame II decompilation

A matching decompilation of *Fatal Frame II: Crimson Butterfly* (PS2, US, SLUS-20766), with the long-term goal of a native PS Vita port.

No game files are in this repository. You need your own copy of the game.

## Status

- The executable is split into 491 source files and 7,805 functions, named from the game's own debug info (`.mdebug`).
- The build reassembles everything from disassembly and matches the original executable byte for byte.
- Code and data are split per object file. The objects come from `.mdebug` (a `.c` file plus the headers compiled into it), and data ownership comes from its statics and globals, plus code references for unnamed read-only data.
- Decompiled to C so far: 78 files in `src/game` (411 functions). The full build with them matches the original.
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

## Draft C (unverified)

`docs/drafts` holds hand-written C guesses for files not yet in `src/game`. They were read by hand from the disassembly and have **not** been compiled or matched. Use them as a starting point, not as finished code.

### Draft progress

| | Functions |
|---|---|
| Drafted in total | 156 |
| Already matched in `src/game` (CBuff, FileSt) | 7 |
| Drafts still useful | **149** |
| Whole game | 7,805 |

Last updated: MapDoor part 3.

| Draft | Functions | Covers | Notes |
|---|---|---|---|
| [CBuff](docs/drafts/CBuff_draft.md) | 6 | CBuff | Already matched in `src/game/CBuff.c` |
| [ChrSort](docs/drafts/ChrSort_draft.md) | 17 | ChrSort | |
| [FileSt / FurnCtl part 1](docs/drafts/FileSt_FurnCtl_part1_draft.md) | 1 + 12 | FileSt, start of FurnCtl | FileSt already matched in `src/game/FileSt.c` |
| [FurnCtl part 2](docs/drafts/FurnCtl_part2_draft.md) | 11 | FurnCtl | |
| [FurnCtl part 3](docs/drafts/FurnCtl_part3_draft.md) | 13 | FurnCtl (end) | FurnCtl complete (36) |
| [FurnLoad](docs/drafts/FurnLoad_draft.md) | 9 | FurnLoad | |
| [IngameScene](docs/drafts/IngameScene_draft.md) | 4 | IngameScene | |
| [StoryScene](docs/drafts/StoryScene_draft.md) | 21 | StoryScene | |
| [MapAnim part 1](docs/drafts/MapAnim_part1_draft.md) | 13 | MapAnim 0x101F18–0x102494 | |
| [MapAnim part 2](docs/drafts/MapAnim_part2_draft.md) | 7 | MapAnim 0x102498–0x102AFF | MapAnim complete (20). Callback −1/id order may be reversed, see MapDoor part 2 |
| [MapManim part 1](docs/drafts/MapManim_part1_draft.md) | 8 | MapManim 0x102B00–0x102D7F | |
| [MapManim part 2](docs/drafts/MapManim_part2_draft.md) | 11 | MapManim 0x102D80–0x10325B | MapManim complete (19) |
| [MapDoor part 1](docs/drafts/MapDoor_part1_draft.md) | 11 | MapDoor 0x103260–0x1036BF | |
| [MapDoor part 2](docs/drafts/MapDoor_part2_draft.md) | 6 | MapDoor 0x1036C0–0x103B0F | |
| [MapDoor part 3](docs/drafts/MapDoor_part3_draft.md) | 6 | MapDoor 0x103B10–0x1040C7 | 23 of 30 |

## Credits

The project layout and `include/macro.inc` follow [Himuro](https://github.com/Mikompilation/Himuro), the Fatal Frame 1 decompilation (MIT).
