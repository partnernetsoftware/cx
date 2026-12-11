# GCC and Clang host drivers for CX

Status: current

English | [中文](HOST-DRIVERS_zh.md)

`cx-gcc.com` and `cx-clang.com` share a CX module planner that expands `.cx` sources before handing compilation and linking to `gcc` or `clang` on `PATH`. Neither is `cx.com`, and neither bundles its host compiler. Running an existing driver does not require `unisacc.com`; building an APE driver requires a bootstrap compiler and packer.

Both drivers are host bootstrap pure-C glue: they orchestrate processes, temporary files and compilation, do not participate in the layering ratchets, and their libc exemption boundary is recorded in `tests/RATCHETS.md`.

## Compile from another project

These commands use a Linux shell. Set `CX_ROOT` to the CX checkout containing both `.com` files and `include/cx.h`. Create two files in a separate project directory:

`answer.cx`:

```c
#pragma cx module answer
int answer_value(void) { return 42; }
```

`main.cx`:

```c
#pragma cx use answer
int main(int argc, char **argv) {
    printf("%d\n", answer_value());
    if (argc > 1) puts(argv[1]);
    return 0;
}
```

```sh
export CX_ROOT="$HOME/repos/cx"
sh "$CX_ROOT/cx-gcc.com" main.cx -O2 -o hello-gcc
sh "$CX_ROOT/cx-clang.com" main.cx -O2 -o hello-clang
./hello-gcc
./hello-clang
```

Each program prints `42`. You can omit `CX_ROOT` when running from the CX checkout root. The driver looks for the checkout in this order: `CX_ROOT`, then `UNISACC_APE_PATH` (the packed `.com` path the unisacc wrapper exports; the driver walks up from its directory), then its own path, then the working directory. Set `CX_ROOT` explicitly when launching an APE from elsewhere and the other paths do not contain the checkout. `CX_ROOT` locates the host prelude; it does not replace the project's `cxroot.tsv`.

If automatic discovery fails, the driver reports an unreadable `.cx` input before suggesting `CX_ROOT`. An invalid explicit `CX_ROOT` is reported as a configuration error.

To link `.cx` and `.c` in one invocation, list both kinds of source. Options such as `-D` and `-include` apply to both; ordinary `.c` files do not get the implicit CX prelude. With `.cx` inputs, `-c` writes a single relocatable object for the whole module plan and any plain C sources. Without `-o`, the object uses the first source's basename with an `.o` suffix in the working directory.

With object, archive, shared-object, or assembly inputs and no `.c`/`.cx` source, the driver makes an object-only link through the host compiler and the same staged publish, so a successful link replaces the output and a failed one leaves it unchanged. Objects may also be mixed with sources in one invocation.

With only one `.c` source, the driver passes the invocation to the host compiler without loading a CX prelude or requiring `CX_ROOT`. With several `.c` sources and `-c`, it compiles each translation unit to a private object and merges them into one relocatable object, then publishes that object atomically; a failed compile or merge leaves an existing output unchanged. This differs from the host compilers, which reject `-c -o` with more than one source file. Without `-o`, the merged object takes the first source's basename with `.o` in the working directory. A native `lnx/x86_64` build and a native build for the other host use the selected compiler's `-r -nostdlib`. A cross `lnx/arm64` build uses `aarch64-linux-gnu-ld -r`, falling back to `aarch64-linux-gnu-gcc -r -nostdlib`; a cross `win/x86_64` build uses `x86_64-w64-mingw32-ld -r`. The driver checks for the relocatable linker before compiling any unit and refuses with a driver-prefixed reason when it is absent, never falling back to the host ELF linker. `win/arm64`, whose `ld.lld` has no `-r` mode, Darwin targets, and unknown targets are refused the same way. Mixed `.c`/`.cx` invocations and single-source compiles keep their existing paths.

`--help` (also `-h` when no source file is given) prints the driver's usage without a source file or host compiler. `--version` (also `-version`) reports the selected host compiler's version from `PATH`, not the bootstrap compiler's version.

With no source file, an option the driver does not recognize is reported as `unknown option '-X' (see --help)` and exits 2, instead of the misleading missing-source message. An invocation with no arguments still reports `-run requires at least one .c or .cx source file`. Options the driver forwards, including attached forms such as `-DNAME`, `-x c`, and `-std=c99`, are not mistaken for unknown ones.

`-save-temps` is refused when any input is a `.cx` source, alone or mixed with `.c` inputs. Both the bare option and attached forms such as `-save-temps=obj` report `CMD: -save-temps is not supported for .cx sources; compile the .c units separately or use unisacc.com` and exit 2 before any temporary directory is created. The CX pipeline is not a cc1/assembler pair, so forwarding the option would either leave random-named `unit*.i`/`unit*.s` files in the working directory (Clang) or silently save nothing (GCC). Pure `.c` invocations keep the host behavior, including the host's own intermediate naming.

`-x c` and `-x none` do not change how a `.cx` input is loaded: the driver still compiles it through the CX pipeline and only the host language selected for `.c` units, if any, follows the option. Unlike the stdin path, the driver never injects or resets `-x` around `.cx` inputs.

The unisacc-only options `-libneed`, `-dump-tokens`, `--warm`, `-ftrim-libc`, and `-fno-trim-libc` are recognized and refused before the host compiler runs, reporting `CMD: option '<opt>' is CX-only; use unisacc.com` and exiting 2, so they never become unrelated cc1, assembler, or linker errors. `-ferror-limit=N` is forwarded unchanged to Clang and rewritten to `-fmax-errors=N` for GCC; the bare form without a value is rejected.

Quoted includes in a `.cx` source search its own directory before explicit search directories, including when the driver rewrites the unit. Units that can consult that directory are recompiled so a newly added sibling header cannot be hidden by a cached object. Units with only literal angle includes still use the object cache.

## Inspect the module plan or compile and run

```sh
sh "$CX_ROOT/cx-gcc.com" -cx-plan main.cx
sh "$CX_ROOT/cx-clang.com" -run main.cx -- demo
sh "$CX_ROOT/cx-gcc.com" -cx-interface answer.cx
```

`-cx-plan` prints the module build plan without emitting a program. Each positional input must exist; a missing one is reported as `cannot read PATH` and exits 2 before any plan is printed. `-cx-plan` writes nothing, so `-o` is refused rather than ignored: the driver reports that `-cx-plan` does not write an output, exits 2, and creates no file. `-run` accepts one or more `.c` or `.cx` sources, builds a temporary executable, and launches it. Arguments after `--` go to the program; this example prints `42` and `demo`. This mode cannot be combined with `-o`. On Windows, the temporary filesystem must support persistent ACLs so the driver can restrict the executable directory to the current user and Local System.

### `-run` binary cache

A successful `-run` publishes the executable into a per-user cache and a later
identical invocation re-executes it instead of rebuilding. The key covers the
driver identity, every argument before `--` in order, every source file by
content, and every unit of the `.cx` module plan by content. A driver below
64 KiB is folded by content. A larger driver, notably the packed driver APE
itself, is folded by a stat identity of path, size, mtime seconds and
nanoseconds, inode, and device, so a hot run does not re-hash several
megabytes. A replacement that keeps both size and mtime is therefore not
noticed; a locally rebuilt driver has a fresh mtime and invalidates the entry
on the next run. The depfile from the build records each include header in
the entry's stamp with its content SHA-256 and a stat identity (size, mtime
seconds and nanoseconds, inode). A hit checks that identity first: when it
still matches, the recorded hash is accepted without reading the file; only a
difference rereads and re-hashes the content. Editing an included header
therefore invalidates the entry, while a touch-only change or a rewrite with
the same bytes still hits. Same size, mtime and inode with different bytes is
not noticed, the same trade as the driver identity. The key also folds the sorted names of every source directory and
every `-I`, `-iquote`, and `-isystem` directory, so a newly added sibling
header changes the key and invalidates the entry. A header that appears in a
directory not covered by those names (for example a system directory) is the
residual gap.

The cache directory is `$CX_RUN_CACHE` when set, otherwise
`$XDG_CACHE_HOME/cx/run`, otherwise `~/.cache/cx/run`, created `0700`. A
symlink in any existing path component disables the cache for that run. Hits
require the binary's SHA-256 and, for every stamped header, either a matching
stat identity or a matching SHA-256 to hold.
Publishing is atomic (temporary file plus rename); a failed build publishes
nothing. Stdin sources (`-run -`) and invocations that already pass `-MD`,
`-MMD`, `-MF`, or `-MP` bypass the cache. Cleanup scans at most 4096 entries,
removes stamps more than 30 days older than the newest entry (the freestanding
APE has no wall clock), then the oldest stamps until the total is under 512 MiB.

`cx tools/check-run-cache.cx --` exercises cold and hot runs, source,
module, and header edits, failed builds, stdin, and two concurrent cold runs.

`-cx-interface` prints the first source module's CXIF header, including its public declarations but not private functions or function bodies. Neither inspection mode requires a host compiler.

A single bare `-` names the standard input as a pure C source on the direct host path; it may be mixed with ordinary `.c` inputs. With no explicit `-x`, the driver injects `-x c` before `-` and restores `-x none` when more inputs follow, so `gcc_cx - < main.c` compiles stdin as C. `-c`, `-E`, `-S`, and `-o` keep the host compiler's meaning: `-c -` writes `./-.o`, `-E -` prints to stdout, and `-S -o FILE -` writes `FILE`. The stdin source is rejected outside that path: `-` may appear only once, cannot be combined with any `.cx` input, and cannot be used with `-cx-plan` or `-cx-interface`; each rejection exits 2 before any temporary directory is created. Under `-run`, stdin is consumed by the compile step, so the program starts with standard input already at end of file, and the program sees `argv[0]` as `-`.

With no build-mode flag, the driver runs the program by default. Use `-o FILE` before any program argument to build without running. With no `--`, the first plain positional argument after a source that is not another source or an `.s`, `.S`, `.o`, `.a`, or `.so` input starts the program arguments. All later tokens are passed unchanged, including `-o` and `--help`. If the first program argument resembles an option or an input file, put it after `--`. Before that boundary the driver still accepts compiler options; in run mode it rejects `-h`, `--help`, and options missing their values before invoking the compiler.

`-E` on a single `.cx` preprocessing unit writes to stdout by default or with `-o -`. With `-o FILE` before or after the source, it writes only to `FILE` and publishes the file only after preprocessing succeeds. A module plan with more than one unit is rejected with status 2 before any output. Pure `.c` preprocessing still passes through to the host compiler.

For `.cx` inputs, `-M` and `-MM` scan the whole module plan with the selected compiler without compiling or linking. They emit one Make rule for the combined object (the first input's basename with `.o` by default), including every source unit and the headers actually read. `-MM` omits system headers, not standard-library source modules; temporary compiler inputs and generated interfaces are never prerequisites. `-MF FILE` writes the rule to a file (`-` means stdout); `-MT` specifies literal targets, `-MQ` quotes targets for Make, and `-MP` adds empty rules for retained headers only. A failed scan does not publish dependencies. A single-source `.c` compile passes dependency options straight to the host compiler. A multi-source pure-C `-c` merge collects dependencies from every translation unit and publishes one rule whose target is the merged object, or the `-MF`, `-MT`, and `-MQ` names when given; it lists every source and every header actually read, `-MD` keeps system headers while `-MMD` drops them, the last of the two wins, and the rule is written only after the merge succeeds, so a failure leaves an existing `.d` untouched.

With `.cx` object or link builds, `-MD` and `-MMD` collect the same dependencies during the actual compilation and write the rule only after the final build succeeds. The rule targets the output: `-c -o out/one.o` writes `out/one.d`, `-o app` writes `app.d`, and a default link writes `a.out.d` (`a.exe.d` on Windows). `-MF`, `-MT`, `-MQ` and `-MP` use the same conventions as above. If both `-MD` and `-MMD` appear, the last one wins. When either is combined with `-M` or `-MM`, only the scan runs and it writes to stdout unless `-MF` is specified. An object-only link writes one rule `<output>: <link inputs...>`: without `-MF` it appends `.d` to the output name, so a default link writes `a.out.d`; `-MD` and `-MMD` produce the same inputs because no compilation step adds headers; the rule is written only after a successful link, and a failed link leaves an existing `.d` unchanged.

A failed module resolution, compilation, object merge, or final link leaves any existing output file unchanged, whether or not dependency output is enabled. Before a link runs, every explicit `.o` input is checked: an unreadable file is reported as `CMD: cannot read PATH`, and an object whose ELF, PE, or Mach-O machine does not match the selected target is reported as `CMD: PATH targets ARCH but this link is TARGET`, both exiting 2 before any output is written. Archive, shared-object, and assembly inputs are not checked. Every final link, including a pure-C invocation with no `.cx` input, writes to a private staging path and renames it over the requested output only after the host compiler exits 0; a failed link leaves the old file byte for byte. The same applies to `-MD`/`-MMD` output: the dependency file is redirected to the staging directory and published only on success, under the host's usual name (`-o app` gives `app.d`, an explicit `-MF` wins, `-MF -` stays on stdout). A target that is a symlink or has more than one hard link keeps its inode: the staged bytes are written through it instead of replacing the link. A missing output directory is left for the host compiler to report in its own words. When the driver cannot create its private compile directory, for example because `TMPDIR` names a missing or unwritable directory, it reports `CMD: cannot create a private compile directory` and exits 2 before compiling; the `-run` path instead reports `CMD: -run failed to start: cannot create a temporary directory`. Compile-only (`-c`), preprocessing (`-E`), assembly (`-S`), syntax-only, dependency-scan, `-save-temps`, and `-Wl,-Map` modes are not staged because they may produce several outputs, text, or intermediate files rather than one link result. `-o-` keeps the host compiler's stdout form and is not staged.

`-S` emits native assembler text to stdout, or to a file with `-o FILE`. A single-unit `-S -o FILE` is published through the same writer as other outputs, so a file on another filesystem is copied instead of failing on a rename across devices. On Linux it also combines multiple `.cx` or mixed `.cx`/`.c` units while keeping their private symbols separate: GCC uses its LTO toolchain; Clang requires `llvm-link-<major>` on `PATH`, matching the Clang major version. If that linker cannot be started or exits nonzero, the driver reports `cannot run llvm-link-<major>` with the required major version and a `PATH` hint, exits nonzero, and leaves no partial assembly output.

On Linux, `-b TARGET`, `--target TARGET`, and `--target=TARGET` select the output architecture for `lnx/x86_64` or `lnx/arm64`. They build without running and preserve `-E`, `-S`, and `-c`. The GCC driver uses native GCC or the corresponding GNU cross compiler on `PATH`; the Clang driver uses the Linux GNU target and the installation's target sysroot and linker. Unsupported product targets, multiple selectors, and combinations with `-run` are rejected rather than silently producing a host executable.

`-t TARGET` selects the same toolchain and defaults to native assembly on stdout (or `-o FILE`). If `-E` or `-c` is present, that mode is kept. The assembly is for the host assembler, not `unisacc.com`'s virtual tape format.

From Linux, `-b win/x86_64` and `--target win/x86_64` build 64-bit Windows PE output. GCC requires `x86_64-w64-mingw32-gcc` on `PATH`; Clang targets MinGW and needs its headers, CRT, runtime libraries, and linker. For a toolchain outside the default search locations, pass `--sysroot`, `-B`, `-L`, and, for Clang, `--ld-path=FILE` as needed. The Linux driver does not execute PE programs.

On Linux, `clang_cx -b win/arm64` builds a standalone ARM64 PE with `aarch64-w64-mingw32-clang` on `PATH` (for example, LLVM-MinGW UCRT). The GCC driver rejects this target. A multi-unit `.cx` object build needs `llvm-link-<major>` on `PATH`, matching the target Clang's major version, to produce one native COFF object. This target is not added to the five-slice APE.

For SHA-256 acceptance, build on Linux with fixed sources and toolchain inputs and pass `-Wl,--no-insert-timestamp` on the final LLVM-MinGW link, as in [`check-host-win-arm64.cx`](../tests/conform/check-host-win-arm64.cx). Setting `SOURCE_DATE_EPOCH=0` alone does not suppress the tested linker’s PE timestamp. Record the SHA-256 of the resulting `.exe` and have the native Windows ARM64 runner verify that hash and run that exact file without rebuilding it.

The Windows x86_64 slices also accept `-b win/x86_64` and both `--target` spellings. They use the native MinGW toolchain on `PATH` and build without running. Other explicit targets are rejected on Windows.

On Linux, `-b osx/x86_64` and `-b osx/arm64` select a Darwin cross toolchain. Clang requires an explicit `-isysroot SDK` or `--sysroot=SDK`, or `-nostdinc` for code without system headers. Use `--ld-path=FILE` to select a Mach-O linker. The GCC driver looks for `x86_64-apple-darwin-gcc` or `aarch64-apple-darwin-gcc`; it never falls back to Clang.

## Option parity with unisacc

The host drivers recognize the option surface that `unisacc.com` documents, but the two are different backends, so behavior diverges outside that surface.

The following options exist only in CX and have no host meaning. The driver rejects each before starting the host compiler, prints `CMD: option '<x>' is CX-only; use unisacc.com`, and exits 2, so they never turn into unrelated cc1, assembler, or linker errors: `-libneed`, `-dump-tokens`, `--warm`, `-ftrim-libc`, `-fno-trim-libc`, `--tapebin`, `-funit`, `--models`, `--nn-dir`, `--no-external-nn`, `--force-origin`, `--emit-host-symbols`, `--strict-resource-flow`, `--resource-ledger`.

`-version` and `--version` are equivalent spellings. The driver handles both itself rather than treating either as a source file, and reports the selected host compiler's version from `PATH`.

Some options that the unisacc documentation describes as accepted and ignored are executed for real by the host driver, because the host compiler is the backend: `-std=`, `-g`, and `-x` reach the host compiler with their native meaning. The same holds for `-L`, `-l`, `-O3`, and `-Os`, which keep the host compiler's search-path and optimization semantics; there is no alias normalization to a unisacc flag.

In the other direction, options that `unisacc.com` still reports as "option not migrated", such as `-shared`, `-pthread`, `-Wl,...`, `-static`, `-B`, `-Wno-*`, and `-m64`, are passed straight through to the host compiler and work there.

## Cross-build an application APE from Linux

```sh
sh "$BOOTSTRAP" "$CX_ROOT/tools/build-cxcc-ape.cx" -- --app \
  "$BOOTSTRAP" "$APE_PACK" "$CX_ROOT/cx-clang.com" targets.tsv app.com main.c
```

`BOOTSTRAP`, `APE_PACK`, and the driver must be absolute paths; the packer must support `--host-pe`. `targets.tsv` must have one row each for `win/x86_64`, `lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, and `osx/arm64`. The first column is the target; each additional tab-separated column is one native compiler argument, without shell expansion. The selected driver builds all sources for all five targets. It writes `app.com` only after all executable formats are checked. The bootstrap runs the orchestration and packer, not the application compiler.

## Build and compatibility scope

- The [build commands](../compiler/README.md#gcc-and-clang-host-drivers) produce both `.com` files at the checkout root. Each APE has five slices. Linux x86_64 was tested natively. Linux ARM64 outputs and driver inspection commands were tested under QEMU; Windows x86_64 PE outputs and driver inspection commands were tested under Wine. Neither is native execution. Both macOS slices were built only; there is no Windows ARM64 slice.
- Module planning and process launching are built in. The host compiler, `include/cx.h` and its companion headers, and library sources remain external. Map `cx-pkgs` in the project's `cxroot.tsv`; the driver does not install it.
- These drivers use the host C compiler's ABI, not the product-side checks provided by `cx.com`. Passing a small module example is not a package compatibility guarantee. For example, `jq-lite` previously exposed a host filesystem ABI mismatch in its `std/sys/fs.cx` dependency.

Run the [Linux host-driver suite](../tests/conform/README.md#linux-host-driver-suite) from the checkout root with `cx tests/conform/check-host-drivers.cx --`. It exercises both installed APEs, including each driver's native self-build. Some sub-checks enter temporary directories; when `CX_ROOT` is unset or empty, the suite exports the checkout root as `CX_ROOT` for those child processes so they can still find `include/cx.h`.
