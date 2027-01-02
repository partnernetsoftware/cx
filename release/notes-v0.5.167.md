# cx v0.5.167 Release Notes

- **Version**: `v0.5.167`
- **Pinned `cx-pkgs` commit**: `30ce4e97120691dec13aaf43d247b2afbd3912d3` (`std.lock.tsv`)
- Release tag: `v0.5.167` -> `bc82dedd52eea4d02154cd9e7303a128dbaa56a8`
- Release assets (six targets): `cx.com` (8019472 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2027-01-02T10:49:58.1690000Z; run 53286790320, attempt 1
- Final SHA-256 checksums: `cx.com` `13ff44bf342760d57767f5991bae8ae6919c008038d8f4f2a642ea03b8398416`; `SHA256SUMS.txt` `7200ca66a37ac45af80007f35a4326a8986cc22a306e3565029b2e8b44172f5f`; `cx.com.prov.tsv` `03639b4c9c5acfb952e315c6b7fdb90379de1cd8c975e3e1c3d964faba724d07`

`v0.5.167` gives division by zero, `INT64_MIN / -1` and the conversion of a floating value to an integer one defined result on all six targets, follows a released pointer further in `cx check` and in safe files, and writes programs that carry the heap checks (`cx build --check`). A short `memcpy` on x86_64 is about eight times as fast. Inside, the Tape has a checker and a written calling convention, and our own tests use neither QEMU nor Wine any more.

## Who needs to recompile

- **A program that runs on arm64 and may divide by zero.** It went on with a wrong number; now it stops, as on x86_64.
- **A program that turns NaN, or a value that does not fit, into an integer.** C leaves the result undefined, and it differed between the processors.
- **A program that relies on `cx check` or `#pragma cx safe`** to find a use after a release. Run the check again; it sees more.
- **Anybody who used `cx run --check` on a program with more than about 16000 heap blocks at a time** (`KI-166-01`): `calloc` could hand out bytes that were not zero. Built programs were not affected.

## What may stop building or change

- **Two declarations of one function that do not agree are refused** (`KI-165-03`), in `.c` and in `.cx` files. The later line won without a message, and a call could pass or read the wrong thing.

  ```c
  long f(int x);
  int f(int x) { return x; }   /* refused */
  ```

  ```
  cx: redecl.c:2: CXM-conflicting-declaration f
  cx: redecl.c:1: previous declaration of f
  ```

  How to update: make both lines say the same. A program that gave the right result by chance, such as `int` beside `long`, is refused too. Still accepted: `int f();` beside a full declaration, a parameter that differs only in `const`, `char p[3]` beside `char *p`, and two names of the same type. Two files that are only linked together are not compared.
- **A safe file with a fault that was not seen before is refused**, and `cx check` warns about it in any `.cx` file. See "A released pointer is followed further".
- **Division, on all six targets:**

  | Expression | x86_64 before | arm64 before | Now, on both |
  |---|---|---|---|
  | `a / 0`, `a % 0` | the program stops | `0`, or the dividend | the program stops |
  | `INT64_MIN / -1` | the program stops | `INT64_MIN` | `INT64_MIN` |
  | `INT64_MIN % -1` | the program stops | `0` | `0` |

- **A floating value to an integer** is cut toward zero and held inside the range of the target; NaN gives 0:

  | Expression | x86_64 before | Now, on both |
  |---|---|---|
  | `(int)3e9` | `-1294967296` | `2147483647` |
  | `(unsigned)-1.0` | `4294967295` | `0` |
  | `(long long)1e30` | `-9223372036854775808` | `9223372036854775807` |

  On arm64 `(int)3e9` changes in the same way. To wrap around on purpose, convert to a wider integer first: `(unsigned)(long long)-1.0` is `4294967295`.

## Changed

### A released pointer is followed further

In a `.cx` file, `cx check` warns and a file with `#pragma cx safe` is refused when a pointer is used

- after `realloc` of it succeeded: `char *r = realloc(p, 9); if (!r) { free(p); return 1; } p[1] = 2;`
- after a function of the same program released it on every path: `static void drop(char *q) { free(q); }` and then `drop(p); p[1] = 2;`
- through a copy in the same function: `char *q = p; free(p); q[1] = 2;`

A copy is now judged like the pointer itself: after `char *q = p; free(p);` the comparison `q == 0` is refused, as `p == 0` already was in v0.5.166. Set the copy to 0 first, or compare before the release.

A cast does not hide the copy: `char *q = (char *)p;` and `char *q = (char *)realloc(p, 9);` are followed as well. Not followed yet, so a mistake there is not reported: a copy whose type is a typedef name (`cp q = p;`) or `char *const`, a cast to a typedef name, and two casts in a row (`(char *)(void *)p`).

`if (0) free(p);` and other conditions that are always false no longer give a false warning.

### `cx build --check`

The written program carries the heap checks of `cx run --check` and gives the same reports: a use after a release, a double release and a write outside the block end it with exit code 120. It was refused with a message. It is slower and larger than an ordinary build; use it for tests. The report names no source line.

### `cx run --check` on Windows

A program may have as many heap blocks as it likes; `malloc` gave `NULL` after 4096. As on Linux and macOS, the first 16384 blocks have a guard page each. Later ones are checked when they are released.

### An array that is too short for `[static n]`

```
cx: st.c:2: warning: CXM-static-array-bound argument 1 of s has 3 elements, fewer than [static 4]
```

The program is built as before.

### Speed

- A `memcpy` of a constant length up to 64 on x86_64 is made of plain loads and stores. A loop that copies a `double` into 64 bits took 35 ns a step and takes 4.3 ns (Linux x86_64, three runs each).
- Compilation: the compiler takes 0.5 % fewer instructions to build itself than v0.5.166 does (Linux x86_64, callgrind in CI). In time there is no difference that we could measure.

### Inside the compiler

- A checker reads the Tape: labels, registers, the balance of the expression stack, the shape of calls. It runs in our tests, not in a build.
- The calling convention of Tape is written down in `spec/tape-cabi.md`.
- Our tests start neither QEMU nor Wine. Programs for arm64 run on arm64 machines; `cx-darwin`, `cx-windows` and `cx-linux` of `cx-pkgs` run programs of other systems on Linux x86_64 as an early check. They do not replace the six native machines.

## Fixed

- `KI-166-01`: `calloc` under `cx run --check` clears a used block. A program with 30000 blocks that releases 12000 and asks for them again found 774062 bytes that were not zero; now none.
- `KI-165-03`: see above.

## What the checks still do not see

- A pointer in a member, an array element or a file-scope variable, and a pointer released by a function of another program part that is not compiled with it.
- `if (!(r = realloc(p, n)))`, with the assignment inside the condition.
- `#pragma cx safe` in a `.c` file has no effect, and there is no message. It works in `.cx` files only. This was so before.
- `cx run --check` does not report an access just before a block (`p[-1]`), one in the rounding at the end of a block whose size is no multiple of 16, a read of memory that was never written, or an index through a pointer into an array on the stack or at file scope.

## System functions of macOS programs

- x86_64: none are new. arm64: two are new, `sigprocmask` and `raise`, and `sigaction` is used by more programs than before. They belong to the stop for a zero divisor, and nearly every arm64 program has them. Counted over the 888 C files of our tests that are built for both processors with both versions.

## Proofs

- No new proof. The one of `cr_rld` stands. The translator from C in `pkgs/proof` of `cx-pkgs` still accepts statements about the bytes of a C string, about `memcpy`, and about two arrays that may overlap, although it does not model them. Do not rely on such a statement. The refusal was planned for this version and is now the first piece of v0.5.168.

## Known issues

Repaired: `KI-165-03` and `KI-166-01`. Open: `KI-165-06`, `#include "stdio.h"` with quotes, and `KI-167-01`, a program of more than 127 modules; both are planned for v0.5.168. Details and evidence: `release/known-issues-v0.5.167.md`.
