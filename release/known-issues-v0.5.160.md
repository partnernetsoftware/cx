# Known issues in v0.5.160

This document records the open known issues in v0.5.160 and accounts for the known issues of v0.5.159. Of the 168 rows that v0.5.159 carried from v0.5.158, 167 were fixed and one was withdrawn there, so none is carried here. Compile-time refusals and limits are in `release/notes-v0.5.160.md`.

## 1. Open known issues in v0.5.160

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-159-01 | On macOS ARM64, a program run with `--check` that is ended by a `SIGSEGV` or `SIGBUS` which another process sent can sometimes be reported as `invalid-access` or `null-dereference`. It then exits with status 120 instead of ending by the signal. In a test where a new child process sent the signal at once, this happened in about 3 of 100 runs. Programs that run without `--check` are not affected. The check that causes it was added in v0.5.159 | `osx/arm64` (`--check` only) | v0.5.159, v0.5.160 | Run without `--check` when testing external `SIGSEGV`/`SIGBUS` delivery | Confirmed natively on M4 in Run `52545342103` (`ddd86907` 31/1000, `439f03ce` 26/1000; 0/500 with 0.1s delay) |

## 2. Disposition of the v0.5.159 known issues

| ID | v0.5.160 Status | Verification Basis |
| --- | --- | --- |
| KI-159-01 | open | no change to the check that causes it |
| KI-159-02 | fixed | `a6c4eb2f`; native Windows x86_64 and ARM64, cx run 52636620023, `7b2c1ff4`: output, error and input of a child process after `dup2`, 8 of 8 on each |
| KI-159-03 | fixed | `20b650f9` and `e13533c0`; native, cx run 52652077971, `44f29d39`: macOS and Windows, x86_64 and ARM64: 4 of 4 on each; Linux ARM64: 58 of 58 cases of stacks that the program provides, 20 of 20 thread cases and 10 of 10 cases in a dynamically linked program, none skipped |
| KI-159-04 | fixed | Linux x86_64, `bb2851f5`: the two published examples print `8 2` and `5 7`, where v0.5.159 prints `2008 1002` and `7 7`. The first example already printed `8 2` at `7b2c1ff4`; `0c82ade4` fixed the same case for modules without an export list, and the alias case |
