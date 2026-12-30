# Known issues in v0.5.160

This document records the open known issues in v0.5.160 and accounts for the known issues of v0.5.159. Of the 168 rows that v0.5.159 carried from v0.5.158, 167 were fixed and one was withdrawn there, so none is carried here. Compile-time refusals and limits are in `release/notes-v0.5.160.md`.

## 1. Open known issues in v0.5.160

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-159-01 | On macOS, a program run with `--check` that is ended by a `SIGSEGV` or `SIGBUS` which another process sent can be reported as `invalid-access`, `null-dereference` or `bus-error`, although it made no invalid access. On ARM64 this can happen at any time while the program computes, not only just after it starts, and the program can then exit with status 120 instead of ending by the signal. On x86_64 it was seen while the program maps memory again and again; the false report is printed, but the program still ends by the signal. Programs that run without `--check` are not affected. The check that causes it was added in v0.5.159 | `osx/arm64`, `osx/x86_64` (`--check` only) | v0.5.159, v0.5.160 | Run without `--check` when testing external `SIGSEGV`/`SIGBUS` delivery | Native, cx run `52682097078`: a program that computes, on M4, and a program that maps memory, on Intel, each reported falsely in 3 of 3 runs of the test. Earlier, cx run `52545342103` on M4: a program that a new child process signals at once, 31 of 1000 and 26 of 1000 runs; 0 of 500 when the signal came after 0.1 s, to a program that sleeps |
| KI-159-05 | A module and the file that uses it, or two modules, include the same header of the program (not one of the C library), and the header defines a structure or union. The compiler refuses a program that passes, returns or copies such an object by value between them, with `Tape parser stopped near`. An include guard or `#pragma once` does not change this. No wrong value was seen: the program is not built | all six targets | v0.5.159, v0.5.160; v0.5.158 with `--via-tape` | Pass a pointer to the object instead of the object | Linux x86_64: v0.5.158 builds the example and prints 5; v0.5.158 with `--via-tape`, v0.5.159 and v0.5.160 refuse it. v0.5.160 refuses it for the other five targets too |

## 2. Disposition of the v0.5.159 known issues

| ID | v0.5.160 Status | Verification Basis |
| --- | --- | --- |
| KI-159-01 | open | no change to the check that causes it |
| KI-159-02 | fixed | `a6c4eb2f`; native Windows x86_64 and ARM64, cx run 52636620023, `7b2c1ff4`: output, error and input of a child process after `dup2`, 8 of 8 on each |
| KI-159-03 | fixed | `20b650f9` and `e13533c0`; native, cx run 52652077971, `44f29d39`: macOS and Windows, x86_64 and ARM64: 4 of 4 on each; Linux ARM64: 58 of 58 cases of stacks that the program provides, 20 of 20 thread cases and 10 of 10 cases in a dynamically linked program, none skipped |
| KI-159-04 | fixed | Linux x86_64, `bb2851f5`: the two published examples print `8 2` and `5 7`, where v0.5.159 prints `2008 1002` and `7 7`. The first example already printed `8 2` at `7b2c1ff4`; `0c82ade4` fixed the same case for modules without an export list, and the alias case |
| KI-159-05 | open | found after the release of v0.5.160 |
