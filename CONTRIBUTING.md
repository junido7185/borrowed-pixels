# Contributing to BORROWED PIXELS

Start with the [English README](README.en.md) or [한국어 README](README.md) for setup and gameplay. The [MIT-licensed Hangul directory](modules/hangul-bitmap/) accepts improvements to the API, examples, and tests. Use issues to report bugs or discuss proposed changes in the rest of the game. Check the license scope before reusing source.

## Report an issue

Include the commit or build you used, Windows version or headless compiler version, steps to reproduce, and the expected and actual behavior. For a failed test, include the suite and the command you ran. For gameplay defects, note the encounter and the settlement choices needed to reproduce the state. Korean and English reports are welcome.

## Validate a change

1. Create a branch from the current default branch. Keep changes to one behavior or module per pull request.
2. Check the [production spec and approved amendments](docs/authority/BORROWED_PIXELS_AUTHORITY_v2.1.md) before changing gameplay. For intended rule changes, open a discussion and link the approved decision in the pull request.
3. Run the Windows regression suite from the repository root.

   ```powershell
   cmake --preset windows-msvc
   cmake --build --preset test
   ctest --preset all --output-on-failure
   ```

4. Run `.\build\windows-msvc\bin\TEST\bp_test.exe` to include the individual suite results in your report. The executable checks 13 suites. The T02 and T09 results each include `combinations=19683`. Use the [Linux headless test command](README.en.md#run-the-headless-tests-on-linux) for changes intended to run outside Win32.
5. Explain the behavior change, the checks run, and the origin and license of any copied or adapted material. For AI-assisted changes, record the tool and the behavior you reviewed against the specification or tests. Include before-and-after contest sizes and replay results if the change affects the game runtime.

## Contest package checks

Use a separate checkout when you need to retain a frozen local executable. The `contest` preset writes the build's executable to `dist/contest/` in the checkout that runs it. To validate the authority files and size of a fresh build, run the following commands there.

```powershell
cmake --preset windows-msvc
cmake --build --preset contest
powershell -NoProfile -ExecutionPolicy Bypass -File tools/verify_authority.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools/measure_dist.ps1 -Path dist/contest -InternalCap 1350000 -HardCap 1474560
```

`tools/verify_dist_contents.ps1` checks the three-file layout and the total recorded in the package's README. Use it on the frozen package or an isolated staging directory with current metadata. A fresh build can change the byte count in the frozen README. The [CI staging script](https://github.com/junido7185/borrowed-pixels/blob/ae4ba8e094ea64658f2b14dab1f308a1cb96e00c/tools/stage_ci_dist.ps1) shows how to validate freshly staged files.

The original `tools/verify_rc.ps1` includes that strict distribution check and launches the game for a window capture. Run it on an isolated checkout. Use `-EvidenceDir build/rc-validation` to place fresh evidence under `build/`. The [T14 handoff](docs/handoffs/T14/OUTPUT.md) records the contest baseline, and the [human checklist](docs/handoffs/T14/HUMAN_CHECKLIST.md) covers manual play and clean-PC verification.
