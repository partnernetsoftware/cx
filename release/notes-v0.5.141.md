# cx v0.5.141 Release Notes

**Known issue: a callback may delete or modify your files.** The default Linux ARM64 backend can call a system or library function instead of a local function pointer or callback parameter with the same name and argument count. For example, `unlink(path)` can remove the file instead of calling your callback. File-scope `static` function pointers are also affected. Rename the pointer and its uses to a project-specific name and rebuild before running. Renaming `isdigit` to `my_callback` restored the expected result (42 instead of 0) under QEMU. Structure member calls do not use this dispatch path.

- **Version**: `v0.5.141`
- **Preflight source**: `df27ed9040d7f64e5ec033d46e470f4adff92ec9`
- **Pinned `cx-pkgs` commit**: `54d9f8638295b6124aab4de12ebd332e71e60876`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- Base surface: escapes 0, nonconformance fixes 0.

## Fixed In

Fixed: Tape win/x86_64 static global fn-pointer tables (SQLite VFS) — v0.5.140 regression; verified natively and with SQLite amalgamation 24/24.

The 24/24 amalgamation result was obtained under Wine. Native Windows checks covered the callback table and `shape-acct`.

| Issue | Affected releases | Fixed in |
|---|---|---|
| On Windows x86_64, `--via-tape` could reject a static function-pointer table or lose the third and fourth arguments of an indirect call. This prevented SQLite from opening a database in `shape-acct`. Tape now preserves user callback signatures while compiling runtime helpers. | v0.5.140 | v0.5.141 |

## New Features and Improvements

- Windows Tape (W2): `shape-acct` with SQLite now passes all 21 native checks on both Windows x86_64 and ARM64. Neither target has an expected failure for database opening.
- Linux CI calibrates the number of prepush shards on slower runners without increasing the 86-second window per shard. Darwin SDK checks warm up `nm` before timing import checks.
- Windows CI reports the outcomes of 24 checks before failing the job, so one failure no longer hides later results. Platform-specific checks can be skipped where inapplicable.
- `FREEZE_PENDING` now distinguishes freeze drafts from published notes. Drafts require four placeholders. Once the release tag is reachable, the notes must contain none and must identify the tagged commit.

## Known issues

- On Windows x86_64, unannotated indirect calls in the default backend remain about 17% slower in the function-pointer microbenchmark. The temporary `win-fnptr-bench` ceiling of 1200 milli (1.20x) was renewed once. The 1050 milli (1.05x) limit applies from v0.5.142. Tape is unaffected.
- The default Windows x86_64 backend still rejects host function-pointer casts returning records with `CXM-win64-fnptr-sret`. Use `--via-tape` for these calls.
- Darwin Tape numeric dispatch through `sy_syscall6` remains unsupported. Use named libSystem operations instead.

## Freeze evidence

- Thin slice: M1 done (target v0.5.140), shared 1%
- Batch 1 APE run 50535776713: 3 shared entries, 95,312 shared bytes, zero alerts. The unsigned package was 5,059,792 bytes.
- Behavioural run 50535776701: native specifications passed on all six targets. Both Windows targets matched the static callback table reference and passed 21/21 `shape-acct` checks. The Windows x86_64 relative benchmark measured 1166 milli.

## Platform Status

The preflight results above are not release credentials. Final platform results and checksums are recorded after qualification and signing.
