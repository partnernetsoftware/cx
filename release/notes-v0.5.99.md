# cx v0.5.99 Release Notes

## Compiler and Language

- The x86_64 and ARM64 back ends now use the promoted left operand to determine the width and signedness of a shift. The previous code could use the shift count's type instead, truncating a 64-bit mask and causing a bootstrapped ARM64 compiler to dereference address `0x1`. The regression suite covers both width directions. The cross-generation ARM64 check compares output bytes from independently built compiler generations; agreement between self-hosted generations alone can miss a miscompilation.
- Added or corrected preprocessor conditionals and macro rescanning, aggregate layout and initialization, bitfields, variable-length arrays (scope unwind and reuse), floating-point constant expressions and `long double`, ternary integer promotion, and function pointer typedef initializers and call results.
- Updated the vendored crypto, stream, textx, path, mem, and sysx packages (`STD_LOCK` 130 rows, including TLS `.bin` fixtures) while preserving cx's libc changes. Runtime fixes include Linux x86_64 stdout buffering, TZif POSIX rule footers, and Darwin `fopen` flags.

## Evaluation Order Note

cx evaluates function arguments left to right; GCC on x86_64 often evaluates right to left; code must not depend on either.

## Verification

The following are freeze-candidate results on Linux x86_64 (final cross-platform release qualification uses the numbered release candidate and its native receipts):

| Check | Observed result |
| --- | --- |
| `DIFF_ORACLE` | 95/95 same; 0 differences, refusals, expected failures, or skips |
| `SYNTAX_MATRIX` | 70/70 same; 0 refusals, differences, crashes, or reference errors |
| `REAL_CORPUS` | 28/28 passed |
| moltbaby compile-only sweep | 56/56 compiled; binaries were not run |
| `TCC_ORACLE` | 137 total: 73 same, 47 compile refusals, 1 runtime difference (non-standard `void main` in `137_funcall_struct_args.c`; 0 real silent diffs), and 16 skipped |

The TCC totals include an exit-status-only difference in `137_funcall_struct_args.c`; it is not counted as `SAME`. On Linux x86_64 with GCC 11.4, the unmodified fixture produced byte-identical stdout under GCC and cx. GCC returned 26 in both GNU89 and C11 modes; cx returned 0. The fixture declares `void main(void)` and has no return statement. The C99/C11 implicit return of zero applies to a conforming `int main`, not this declaration. Changing only `void main` to `int main` yields GCC exit status 26 in GNU89 mode and 0 in C11 mode, with the same stdout.

To reproduce the original case from the source tree:

```sh
case_file=tests/tcc-oracle/137_funcall_struct_args.c
cc -std=gnu89 "$case_file" -o /tmp/tcc137-cc
sh ./cx.com "$case_file" -o /tmp/tcc137-cx
/tmp/tcc137-cc > /tmp/tcc137-cc.stdout; printf 'cc rc=%s\n' "$?"
/tmp/tcc137-cx > /tmp/tcc137-cx.stdout; printf 'cx rc=%s\n' "$?"
cmp /tmp/tcc137-cc.stdout /tmp/tcc137-cx.stdout
```

The source release-blocker table marks `narrow-trunc`, `narrow-trunc-sizeof`, and `struct-assign` fixed; the local release-gate replay verifies all entries. Final release qualification must use the numbered candidate and its own receipts.

## Known issues

- `struct-assign`: tracked in `facts/release-blockers.tsv` and verified by `tools/release-gate.cx`.
- Linux x86_64's built-in size-class allocator is single-threaded; `malloc` and `free` are not thread-safe.
- Native ARM64 CI results for Linux, macOS, and Windows are pending on the final release candidate. Local QEMU debugging and cross-generation byte comparison do not establish native runner success.
