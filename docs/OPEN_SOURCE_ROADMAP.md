# Open-source development roadmap

BORROWED PIXELS provides a reference implementation of a compact native game. The first reusable deliverables will be a procedural Hangul bitmap library and small build verification tools. The dates and scope of public releases depend on rights review and reproducible tests.

## 1. Prepare the repository

- Review the [contest and source provenance](OPEN_SOURCE_REVIEW.md) and publish a precise license scope after the maintainer verifies the rights and approves publication.
- Document the Windows build and the Linux headless test path in [English](../README.en.md) alongside the [Korean portfolio](../README.md).
- Record the test, replay, and package baselines before changing the runtime. Use the [T14 handoff](handoffs/T14/OUTPUT.md) as the frozen contest reference.

## 2. Extract components

| Order | Component | Standalone deliverable and verification |
| --- | --- | --- |
| 1 | Hangul bitmap renderer | Expose an 8×12 bitmap row API for precomposed Unicode Hangul. CMake library and terminal demo on Windows and Linux. Document input range, bit order and behavior outside the range. Check edge cases and bit-for-bit parity for all 11,172 glyphs. Keep text layout, localization, and draw-to-screen code in the game adapter. |
| 2 | Build and binary-size verification | Document and package a size-budget check usable by other CMake projects. Demonstrate file allowlists, optional per-file sizes and deterministic hashing, with fixtures for boundaries, missing files, and unexpected files. Keep the existing contest check as the compatibility baseline. |
| 3 | Audio synthesizer | Separate waveform, voice mixing, envelopes, and caller-provided PCM buffers from `waveOut`, game cues, and encounter policy. Ship a short WAV-generating example and tests for sample parity, buffer boundaries, and voice limits. |
| 4 | Deterministic state and conservation | Extract bounded conservation checks and transactional transfer primitives. Keep TILE account names, save layout, and game rules in game adapters. Include a two-account transfer example, rejected-transfer tests, and replay hash comparison. |
| 5 | Branch-state enumeration | Provide deterministic finite choice enumeration and a caller-supplied state validation check. Demonstrate a small decision tree with known failure paths and retain the original 19,683-combination ledger and precedent tests as integration regressions. |

Each module needs a standalone build guide, API documentation, a minimal runnable example, and automated tests. Compare Windows game regressions, fixed replay hashes, and a fresh contest size against the baseline after each extraction. Record targeted timing measurements for each runtime change using the same hardware, compiler, and workload before and after. Headless Linux tests cover portable code and game logic. Playable releases target Windows.

## 3. Release and maintain

- Make Windows and Linux regression runs visible on pull requests and the default branch. Start from the repository's existing CI review branch and verify the workflow on the actual release revision.
- Prepare GitHub Releases with a changelog, source scope, supported platforms, build instructions, package sizes and SHA-256 checksums. Track contest snapshots independently from later releases.
- Maintain English and Korean developer guides, an issue template that captures reproduction steps, and a PR template for test evidence and source attribution.
- Document the original specification, AI-assisted implementation, independent review, and human acceptance workflow. Publish runnable examples with each module so new contributors can verify behavior locally.
