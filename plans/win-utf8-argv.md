# Windows UTF-8 argv (v0.5.135)

Owner: 2:omp-cc3. Status: ruled by cc (v0.5.135): layer A only; layer B is a recorded to-do.

## Problem

A cx program on Windows gets `argv` from UCRT `_configure_narrow_argv`, which splits
`GetCommandLineA`: the command line converted to the process ANSI code page (CP_ACP, e.g.
1252 or 936). Any argument outside that code page is replaced by `?` before `main` runs, and
an argument inside it arrives in the legacy encoding, not UTF-8. Everything else in cx on
Windows is UTF-8: cx-pkgs `std/sys` converts paths, environment and spawn command lines with
`CP_UTF8` (`std/sys/fs.cx`, `std/sys/env.cx`, `std/sys/proc.cx`). So `cxawk -f é.awk` or
`cxsh -c 'echo 漢'` cannot work, and a path taken from argv cannot round-trip into `std/sys`.

## Design

Two layers. Proposal: layer A lands in v0.5.135; layer B only if cc rules that Windows before
1903 must be supported (see "Why B waits").

### A. Manifest `activeCodePage` UTF-8

`src/cx_pe64.cx` `p_resources` already embeds an application manifest (asInvoker). Add

    <application xmlns="urn:schemas-microsoft-com:asm.v3"><windowsSettings>
    <activeCodePage xmlns="http://schemas.microsoft.com/SMI/2019/WindowsSettings">UTF-8</activeCodePage>
    </windowsSettings></application>

On Windows 10 1903 / Server 2022 and later the process ACP becomes 65001: `GetCommandLineA`,
narrow UCRT functions (`_open`, `fopen`, `getenv`, `_access`, ...) and `GetACP()` all use UTF-8.
Older Windows ignores the element (no failure). Cost: about 230 bytes of `.rsrc` per image.

### B. Wide argv converted to UTF-8 at startup

Replace the narrow argv step in both Windows entry sequences (`cx_codegen_x86_64.cx` around the
`_configure_narrow_argv` / `__p___argv` fixups, `cx_codegen_arm64.cx` around line 7281):

1. `_configure_wide_argv(1)` instead of `_configure_narrow_argv(1)`.
2. `__p___argc()`, `__p___wargv()`.
3. Two passes of `WideCharToMultiByte(CP_UTF8, 0, wargv[i], -1, ...)`: the first sums the
   sizes, one `malloc` holds the pointer array (argc + 1 entries) and all strings, the second
   fills it. `argv[argc] = 0`.
4. Pass that block as `argv` to `main`; `__argv` itself is left to UCRT.

New imports and their `pe_import_rets` rows: `_configure_wide_argv` `i`, `__p___wargv` `q`
(api-ms-win-crt-runtime), `WideCharToMultiByte` `i` (kernel32). `win-import-rets` covers them.
No new platform `#if`: the sequence lives in the Windows entry emitters next to the existing one.
The Tape backend uses the same entry stub, so it inherits the change.

Unpaired surrogates (possible in a Windows command line) are converted with flags 0, giving
U+FFFD, the same as Rust/Go; the test records that choice.

### Not in scope

Console output: activeCodePage does not change the console code page (`SetConsoleOutputCP`);
whether cx should set it is a separate evaluation, not part of this change.  Also out of scope:
`wmain`, and the environment block (already UTF-8 in `std/sys/env.cx`).

## As built (layer A)

- The manifest in `src/cx_pe64.cx` reaches every PE cx writes: user programs, the Windows slices
  and outer PE of `cx.com` (`tools/ape-pack.cx` validates the same bytes), and `px.exe`.
- `tools/check-pe-hygiene.cx` compares the manifest byte for byte (gate `pe-hygiene`, with a
  negative control on the activeCodePage value); `--manifest PATH` checks any cx-built PE,
  including one with its own VERSIONINFO, and refuses it again with the value flipped.  CI runs it
  on both Windows slices and `cx.com` (cx-ape-matrix).  `px.exe` is built by the pinned release
  compiler, so its check joins px-sign when the bootstrap pin reaches v0.5.135.
- `tools/check-utf8-argv.cx` (gate `utf8-argv`, all six native targets): ASCII, Latin-1, CJK,
  an astral character, a space and an empty argument, for a built program (default and Tape) and
  for `cx -run` in process.  It is built by the cx under test so that its own spawn runs under
  the UTF-8 page.
- Mutant `win-manifest-no-acp` is killed by `pe-hygiene`.
- Minimum version: Windows 10 1903 / Server 2022 (README); before that an argument outside the
  ANSI code page still arrives as `?`.

## Unpaired surrogates

cx spawns through `CreateProcessA`, so a UTF-8 driver cannot produce a lone UTF-16 surrogate.  Per
the cc ruling the Windows behavioural job starts the probe from pwsh with `[char]0xD800`
(CreateProcessW) on both Windows targets and asserts the bytes the system gives, expected U+FFFD
(`efbfbd`); the first native run decides, and any other result is recorded here and in README.
To-do for v0.5.136: evaluate moving cx `__cx_win_spawn` to CreateProcessW (no design yet).

## Tests (T1, T2, T5)

- `tests/spec/win_utf8_argv.c` and a block in `tools/ci-behav-win.cx` (`WIN_UTF8_ARGV`), run on
  win/x86_64 and win/arm64, default and `--via-tape`. The driver spawns the probe with
  `CreateProcessW` and the arguments: ASCII, Latin-1 (`é`), CJK (`漢字`), an astral character
  (U+1F600), an argument with spaces and quotes, an empty argument, and an unpaired surrogate.
  The probe prints each argv entry as hex bytes; the driver compares with the expected UTF-8
  (U+FFFD for the surrogate) and checks that `argv[argc]` is null.
- Red: the current compiler gives `3f` (`?`) for the CJK and astral entries on the GitHub
  Windows runners (ACP 1252). Recorded in the commit as run id + observed vs expected.
- `tools/check-pe-shape.cx` (or a new check of the manifest bytes): the manifest contains the
  activeCodePage element exactly once; negative control removes it.
- Mutant: `win-manifest-no-acp` (the activeCodePage element dropped) is killed by WIN_UTF8_ARGV
  (CJK entries become `3f`) and by the manifest check.
- Linux/macOS are unchanged; their argv is already bytes.

## Why B waits

Every native Windows runner cx uses (windows-2022, windows-2025, windows-11-arm) honours
activeCodePage, so with A in place B changes no observable byte there: a mutant reverting B
survives, and B would land with no native evidence (AGENTS: untested is never PASS). B becomes
testable only with a runner older than 1903 or a probe that disables A, which tests a
configuration no shipped image has. If cc requires pre-1903 support, B lands with such a
runner as its evidence.

## Gates and sizes

`win-import-rets` rows for the three imports, `size-baseline.tsv` for Windows images (not the
Linux self-host rows, which are unaffected), iat-layout decoding of the new entry sequence,
unwind check of the entry function (frame size changes on arm64).

## Risks

- Programs that relied on ACP argv (legacy-encoded file names) change behaviour. cx has no such
  consumers: `std/sys` already treats every narrow string as UTF-8.
- A manifest the loader rejects stops the process before `main` (side-by-side error). The
  manifest check plus the native WIN behaviour run on both Windows targets guard this.
