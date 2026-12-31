# cx v0.5.163 Release Notes

- **Version**: `v0.5.163`
- **Pinned `cx-pkgs` commit**: `f43b042224c74e708c61d62167b16f1a53722725` (`std.lock.tsv`), the same as in `v0.5.162`
- Release tag: `v0.5.163` -> `719b27604e10291d6bc0b17ef28c4673d9018489`
- Release assets (six targets): `cx.com` (7303632 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-31T13:15:23.5699999Z; run 52971009059, attempt 1
- Final SHA-256 checksums: `cx.com` `5c7e2ae366a478e4984ee7d880d9a463faae9c1cb3c7e82107db5f6dd137a98a`; `SHA256SUMS.txt` `0188faa22809695ce3001365c1a5cee6c4a99acfee3f80aa58b84f0eaac87e6d`; `cx.com.prov.tsv` `c8a188adf958f6a1085532d8fc102519018b94279fe717f229ed17ddad7e33fb`

`v0.5.163` closes two holes: a read that `#pragma cx safe` missed, and a way round the export list of a module. `cx check` now looks for memory faults in every `.cx` file. The checks of `#pragma cx safe` are much faster. The option `--via-tape` is gone.

## Who needs to recompile

- A program with `#pragma cx safe` that has a `case` or `default` label inside a loop of its `switch` (`KI-162-01`). Compile it again to see whether it has a fault that older versions did not report. A program without such a fault does not change.
- A `.cx` program or a C module that declares by hand a function of a module (`KI-162-02`). If the declaration goes round the export list or has another type, the program is refused now, see below.

## What may stop building

- **`--via-tape`**: refused with exit status 2 and `cx: --via-tape: the old back end was removed; Tape is the only one, and needs no option`. How to update: leave the option out. It has had no effect since `v0.5.159`. A script that must also run with `v0.5.158` has to pass it only there.
- **A function of a module that the module does not export, declared by hand in a `.cx` file or in a C module**: refused with `CXM-private-function`, also when the type in the declaration is right. Before, a declaration of the wrong type gave a wrong value without a message.

  ```c
  #pragma cx use m
  extern int secret(int);              /* refused when the file uses secret */
  ```

  How to update: export the function in the module (`#pragma cx export secret`), take the declaration out, and call it through `#pragma cx use m`. A declaration that nothing uses, and a module without an export list, are not refused. A plain C file, one without `#pragma cx module`, still reaches such a function by a declaration.
- **A function that a module exports, declared by hand with another type in a `.cx` file or in a C module**: refused with `CXM-declared-otherwise`, the line and the module. Before, `extern double pub(double);` for `int pub(int)` gave 0 without a message. This also refuses declarations that happened to work, such as `int len(char *s);` for `int len(const char *s)`, `long long` for `long`, or a result declared `void`. How to update: take the declaration out; `#pragma cx use` brings the right one. The same type, also written as `size_t` for `unsigned long`, and an empty list `int f();` still build.
- **A program with `#pragma cx safe` whose fault was not seen before** (`KI-162-01`): refused with `CXM-E293`, `CXM-E294` or `CXM-E296`. How to update: write the variable on every path, or do not use the value after it was moved or freed.

## Added

### `cx check` warns about proved faults in every `.cx` file
- `cx check` looks at files without `#pragma cx safe`, too. It warns about what it proves wrong: a read of a variable that was never written, a null pointer that is followed, a use after free, a double free. The exit status does not change.

  ```c
  int main(void) { int x; return x; }
  /* cx check: e.cx:1: warning: CXM-E293 read of local 'x' without definite initialization */
  ```

- An ordinary build and `cx run` do **not** give these warnings: the check would add about 60 % to the work of the compiler. Run `cx check` before you commit. A file with `#pragma cx safe` is refused as before.
- What the checker cannot prove is only counted, in one line at the end. The new option `cx check --unproven FILE` lists each place, and also each function that returns an owned block without `#pragma cx owns`.
- **No warning does not mean no fault.** Of six faults that we know in our own repositories, the default report names one; `--unproven` lists all six, and `#pragma cx safe` refuses all six.
- A program that uses modules of `cx-pkgs` gets no warnings about those modules; `cx check` of the library file itself gives them.
- Places that are not proven, counted on Linux x86_64: 3866 in 253 of the 505 `.cx` files of `cx`, and 18356 in 913 of the 2044 files of `cx-pkgs` `80407d58`.
- `cx check` takes about a quarter longer than in `v0.5.162`.

### Warning: a pointer to another structure
- `void g(struct A *); struct B b; g(&b);` gives the warning `CXM-struct-pointer`. The program is built as before. It holds for arguments, assignments, initializers in a function and results. `void *` and a cast are silent.
- `cx run` does not keep a program with this warning in its cache. The program is compiled again at each start, and warns again, until the warning is gone.

## Behavioral changes

### The run cache has a limit on the number of programs
- The cache of `cx run` keeps at most 4096 programs, besides the limit of 1024 MB. It is trimmed at most once in 15 minutes; until `v0.5.162` it was once in 24 hours, and the number was not limited.
- `CX_RUN_CACHE_MAX_ENTRIES` and `CX_RUN_CACHE_GC_INTERVAL` (seconds) change this. Programs that run, and those used in the last 20 minutes, stay.

### Names that a module does not export
- The names of one module stand in one message, each once: `call to undeclared functions h1, h2 (private to m)`. A name that is used on another line has that line behind it.
- A call of a function that a C module keeps to itself has the same message now. Before, it was reported as an implicit declaration, without the module.

## Improved

- The time for the checks of `#pragma cx safe` grows with the size of the program, not with its square. On Linux x86_64 a file with 800 small functions took 0.09 s instead of 0.37 s with `v0.5.162`; the same file without the pragma takes 0.07 s.
- A file of any size is checked. `v0.5.162` refused a very large one as `too large or unbalanced for the flow check`. Brackets that are nested deeper than 4096 are still refused.

## Fixed: correct programs that were refused

- A macro that writes a whole function or declaration, called at file scope without a `;`, in front of another function. The module said that it exports a name but does not define it.
- Under `#pragma cx safe`: a `switch` that writes a variable on all paths, with the `default` inside a loop; an array that is written in a loop body that such a label or a `goto` enters.

## Fixed known issues

`KI-162-01` and `KI-162-02` are repaired. `KI-159-05` stays open. Details and evidence: `release/known-issues-v0.5.163.md`.

## Known issues found after the release

| ID | Phenomenon | Target / Backend | Version Range | Workaround | Measurement Basis |
| --- | --- | --- | --- | --- | --- |
| KI-163-01 | A `//` comment that ends with a backslash goes on in the next line (C99 5.1.1.2). The front end knows this; the reading of the module lines and the checks of `cx check` and `#pragma cx safe` do not, and take the next line as code. So a correct program can be refused: `// old line \` and then `*p = 1;` after `free(p)` is reported as a use after free (a warning in `cx check`, an error under `#pragma cx safe`); a `#pragma cx use` or `#pragma cx export` in the next line is obeyed; a next line that starts with `/*` hides the code up to the next `*/`, and a function defined there counts as not declared. A comment whose `/*` is cut in two by a backslash at the end of the line is not recognized either. The checks can also miss a fault: code that such a `/*` hides is not looked at, so a second `free(p)` in it gives no message in `cx check`, and in one shape `#pragma cx safe` accepts it, too. No wrong value was found in the shapes that were tried | All six targets, before code is generated | `v0.5.163` and earlier (tried: `v0.5.115`, `v0.5.158`, `v0.5.160`, `v0.5.162`) | Do not end a `//` comment with a backslash; put a full stop or a space and a word behind it | Built on Linux x86_64 with each of these versions. The missed fault was seen with `v0.5.162` and `v0.5.163`; `v0.5.158` refused that program. Planned repair: `v0.5.164` |
| KI-163-02 | A `.cx` module has a function that it does not export and that is marked `weak`, or `inline` without `static`. When another file of the program has a function of the same name, the calls inside one of the modules can reach the function of the other. The program is built without a message and can give a wrong value. It is enough that one of the two functions is marked so. The other file can be another `.cx` module or a `.c` file; a private `weak` function of a C module was seen to be affected in one order of the files | Seen on Linux x86_64; the choice is made before code is generated, so all six targets are expected to be affected; the other five were not measured | `v0.5.163` and earlier (tried: `v0.5.158`, `v0.5.160`, `v0.5.162`; `weak` also `v0.5.130`) | Mark a function that the module does not export `static`, or `static inline`, and leave out `weak`; or give it a name of its own | Built and run on Linux x86_64: of nine pairs (plain, `weak`, `inline`) in two `.cx` modules only plain with plain was right in `v0.5.162` and `v0.5.163`; `v0.5.158` and `v0.5.160` refuse that one. No module in `cx` or `cx-pkgs` was found that is affected. Planned repair: `v0.5.164` |

## Limits

- `#pragma cx safe` is still off unless a file asks for it.
- With the pragma some correct programs are still refused with `CXM-E293`: a variable that a call fills under a condition and that is read only when that call returned success, and an array with a type made by `typedef`. Until it is repaired, give the variable a value at its declaration.
- A module file with a declaration in a group that `#if` skips, such as `int only_windows(int a);` under `#if defined(_WIN32)`, is refused with `declares only_windows but does not define it`. Older versions do the same. Put the declaration inside the function that uses it.
