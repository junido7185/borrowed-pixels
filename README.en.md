# BORROWED PIXELS

[한국어 포트폴리오](README.md) · [Contributing](CONTRIBUTING.md) · [Development roadmap](docs/OPEN_SOURCE_ROADMAP.md)

BORROWED PIXELS is a fixed-screen 2D action game built in C++20 with the Win32 API for a 1.44 MB game development contest. The world has exactly 1,440 TILE. Firing spends part of your body, and you can reclaim TILE scattered by collisions. Nine settlement choices redistribute ownership and shape which of five endings you reach.

![Act 1 combat. The player and an opponent exchange projectiles made from their own TILE.](docs/portfolio/combat.gif)

## Engineering highlights

| Feature | Implementation and evidence |
| --- | --- |
| Hangul bitmap rendering | Composes all 11,172 modern precomposed Hangul syllables in an 8×12 cell. The standalone C++20 library comes with a CMake target, an ASCII preview, and an exhaustive parity test. [Module](modules/hangul-bitmap/) · [Game tests](tests/bp_render_font_ui_tests.cpp) |
| Synthesized audio | Generates 48 kHz stereo audio from triangle, pulse, and noise voices. The game sends the mixed samples to Windows through `waveOut`. [Synthesizer and game audio](src/bp_audio.cpp) · [Windows host](src/bp_win32.cpp) |
| Deterministic gameplay | Runs at 60 fixed simulation ticks per second. A 4,096-tick replay must match state hash `0x61646592`. [Replay test](tests/bp_game_input_math_tests.cpp#L343-L353) |
| Resource conservation and choice coverage | Physical and ownership ledgers each conserve 1,440 TILE. The ledger and precedent suites independently check all 19,683 combinations of the nine three-way settlements. The test executable runs 13 internal suites through one CTest entry. [RC test results](docs/evidence/T14/test-results.txt) |
| Compact distribution | The frozen contest executable is 290,304 bytes. Its three-file package is 292,810 bytes under a 1,474,560-byte limit. The package needs no external art, font, or audio files. [Size evidence](docs/evidence/T14/dist-bytes.txt) |

The game uses the same Hangul code as the standalone library. See the [development roadmap](docs/OPEN_SOURCE_ROADMAP.md) for the other components.

## Build and run on Windows

Use Windows 10 or 11 x64, Visual Studio 2022 or Build Tools 2022 with Desktop development with C++ and the Windows SDK, CMake 3.25 or later, and PowerShell. Run these commands from the repository root.

```powershell
cmake --preset windows-msvc
cmake --build --preset test
ctest --preset all --output-on-failure
cmake --build --preset debug
.\build\windows-msvc\bin\DEBUG\bp_debug.exe
```

Use W/A/S/D to move, the mouse to aim, left click to fire, right click to reclaim, and Space to dash. Use 1/2/3 to select a settlement option and Enter to confirm. The [Korean README](README.md#조작법) has the full keyboard and gamepad controls. The save file lives at `%LOCALAPPDATA%\BorrowedPixels\save.bin`.

The contest preset writes `BorrowedPixels.exe` into `dist/contest/`. See the [contest README](dist/contest/README.txt) and [distribution checks](CONTRIBUTING.md#contest-package-checks) before rebuilding that package.

## Run the headless tests on Linux

The Windows game uses Win32. To run the simulation and test code on Linux without a window, use Bash and GCC to compile the same test sources with `bp_win32.cpp` omitted. The portfolio run used GCC 13.3 and a compatibility header for two MSVC test helpers.

```bash
mkdir -p build/headless
mapfile -t sources < <(find src -maxdepth 1 -name '*.cpp' ! -name bp_win32.cpp | sort)
g++ -std=c++20 -O2 -include tools/portfolio/msvc_shim.h \
    -DBP_TEST=1 -DBP_ENABLE_ASSERTS=1 -Isrc -Imodules/hangul-bitmap/include \
    tests/*.cpp "${sources[@]}" modules/hangul-bitmap/src/hangul_bitmap.cpp \
    -o build/headless/bp_test
env -u BP_T03_EVIDENCE_DIR ./build/headless/bp_test
```

[GCC test record](docs/evidence/portfolio/gcc-linux-test-results.txt) · [Headless gameplay capture](tools/portfolio/headless_capture.cpp)

## Status and provenance

- The game is an `RC_CANDIDATE`. Manual play and balance assessment, along with checks on additional Windows PCs, remain pending in the [release-candidate checklist](docs/handoffs/T14/HUMAN_CHECKLIST.md).
- Known UI issues include overlapping settlement labels and a clipped combat hint. The [Korean portfolio](README.md#알려진-ui-문제) shows both issues and their source locations.
- [@junido7185](https://github.com/junido7185), credited in the game as DEV_SLIME, directed the design and specifications and reviewed the AI-assisted implementation. The gameplay captures come from the game's simulation and renderer driven by a scripted input harness.
- The [MIT license](modules/hangul-bitmap/LICENSE) covers the [Hangul Bitmap module](modules/hangul-bitmap/) directory. The contest distribution has its own [rights notice](dist/contest/LICENSES.txt). [Project provenance](docs/PROVENANCE.md) · [Rights log](docs/RIGHTS_LOG.md)
