# The cx language and standard library: P4 starting draft

Source: `prd_cx_spec.md` from unisacc commit `f764afc4de3d583e5e7470e4aba8d2d6dc99c01f`. This edition translates its language, API and usage conventions and separates them from the old repository's build layout and release procedure. The source's command receipts were collected on Linux x86_64 with the old launcher; they do not qualify the current compiler or any other target. The [spec index](README.md) preserves the historical clause families. The clause IDs below are working IDs for P4; where a historical ID is mentioned, it is a cross-reference, not a reassignment.

**Status.** A requirement says what future conformance tests must establish. Implementation notes describe source or a specific measured version; neither a roadmap item nor source presence is a PASS. [The product map](../prd.md) tracks current status. P4 should attach each clause to executable positive and refusal cases, with results by backend and native target, and produce an API inventory from the pinned package sources.

## CX-L: Language and execution

### CX-L-1 Source language

A `.cx` unit uses C99 function bodies with a limited set of compiler extensions. The module facilities are pragma directives, not new expression syntax. The compiler also supports selected later C constructs; do not infer complete C11 support or all of POSIX from acceptance of one construct. An unsupported construct must not silently compile to a different operation. ISO C oracle cases use a system C compiler as the reference for defined behavior; undefined or unspecified cases do not establish a portable result.

### CX-L-2 Mode and arguments

```text
cx -run FILE.cx -- ARG1 ARG2
cx FILE.cx -o OUT
cx -cx-plan FILE.cx
cx -cx-interface MODULE.cx
```

The legacy invocation uses `--` to separate compiler arguments from program arguments. Without it, a program option such as `-o` can be consumed by the compiler. Use in-memory execution for scripts and a named output when inspecting or validating an executable. There is no object output: `-c` is refused. `-cx-plan` inspects the unit graph; `-cx-interface` inspects the derived interface. For a compiler with the P2 `run` command, `cx run FILE.cx ARG1 ARG2` is the corresponding script form: arguments after `FILE.cx` are program arguments. P2 must prove this, including an empty argument and a literal `--`, rather than assume it of older versions.

A run cache may key compilation on source, dependencies and compiler options, but must not include arguments used only at program execution. The frozen implementation cut the key at `--`; its roughly 7 ms warm and 4.5 s cold figures are historical measurements, not a cx performance guarantee.

### CX-L-3 Target and data model

The cx data model is LP64 on Linux, macOS and Windows, for x86_64 and arm64: `int` is 32-bit, `long` and pointers are 64-bit. In particular, the Win64 host C compiler's LLP64 layout is not a reference for those widths. Separate language data model from the host calling convention and platform ABI. Verify platform behavior on the corresponding native runner; cross-emission and executable-format inspection are separate checks.

## CX-M: Modules, interfaces and roots

### CX-M-1 Declaration and visibility

```c
#pragma cx module NAME
#pragma cx use PACKAGE.MODULE
#pragma cx use PACKAGE.MODULE as q
#pragma cx use PACKAGE.MODULE::function
#pragma cx use PACKAGE.MODULE::function as alias
#pragma cx dock
```

`module NAME` declares a reusable unit; `NAME` matches its file stem, and the unit does not define `main`. Entry units may omit `module`. A `use` imports the module's public surface, or a named public function. A symbol alias does not change the owner of the symbol. It is a name of the file with the `use` only: there it stands for the function, and the word it replaces stays free for the file's own names, as the alias does in every other file. The file's own object, parameter, member, macro or `static` function of either name goes first. An alias is refused if it is a keyword, names two functions, is a public function of another module the file uses, or is a function the file defines without `static`. A C file of the program, which has no `use`, can declare the function and call it by the alias, unless the program or the library has a function of that name or two files give the alias to different functions. Keep private implementation functions and state `static`; a sibling's `use` or a transitive dependency does not grant permission to call functions that were not imported. The planner can still make transitive type declarations available to interpret a direct interface. The graph must be acyclic (`module cycle`).

A whole-module alias brings every public name behind `::`; a single-name use brings only that name, optionally under another name.
An unqualified whole-module use brings every public name without a mark. Prefer one of the first three forms below in new code; the fourth
is useful when a file works with one module throughout. Functions, types and enum constants support all four forms. A listed macro supports
all but a single-name alias; use a module alias to qualify it instead. One directive takes one name, not a list or wildcard.

The examples are executed by `tools/check-use-forms.cx`. In a use cell, `<br>` separates directives; each starts with `#pragma cx` in the
generated file. `ok` specifies the program's exit status; `refuse` specifies the diagnostic required from the compiler.

| Case | Use directive(s) | Probe | Expected |
|---|---|---|---|
| module-alias | `use mem.heap as heap` | `int main(void) { return heap::mm_zalloc(8) + heap::mm_other() + heap::LIMIT; }` | ok 27 |
| one-name | `use mem.heap::mm_zalloc` | `int main(void) { return mm_zalloc(8); }` | ok 18 |
| symbol-alias | `use mem.heap::mm_zalloc as heap_new` | `int main(void) { return heap_new(8); }` | ok 18 |
| whole-module | `use mem.heap` | `int main(void) { return mm_zalloc(8) + mm_other() + LIMIT; }` | ok 27 |
| whole-and-alias | `use mem.heap<br>use mem.heap as heap` | `int main(void) { return mm_zalloc(8) + heap::mm_zalloc(9); }` | ok 37 |
| qualified-collision | `use mem.heap as heap<br>use mem.other as other` | `int main(void) { return heap::mm_zalloc(8) + other::mm_zalloc(8); }` | ok 46 |
| alias-hides-plain | `use mem.heap as heap` | `int main(void) { return mm_zalloc(8); }` | refuse call to undeclared function mm_zalloc |
| one-name-hides-other | `use mem.heap::mm_zalloc` | `int main(void) { return mm_other(); }` | refuse call to undeclared function mm_other |
| alias-hides-old | `use mem.heap::mm_zalloc as heap_new` | `int main(void) { return mm_zalloc(8); }` | refuse call to undeclared function mm_zalloc |
| list-brackets | `use mem.heap::[mm_zalloc, mm_other]` | `int main(void) { return 0; }` | refuse bad symbol name "[mm_zalloc," |
| list-braces | `use mem.heap::{mm_zalloc, mm_other}` | `int main(void) { return 0; }` | refuse bad symbol name "{mm_zalloc," |
| package-wildcard | `use mem.*` | `int main(void) { return 0; }` | refuse bad module name "mem.*" |
| module-wildcard | `use mem.heap::*` | `int main(void) { return 0; }` | refuse bad symbol name "*" |
| dot-qualification | `use mem.heap as heap` | `int main(void) { return heap.mm_zalloc(8); }` | refuse CXM-undeclared-name heap |
| keyword-alias | `use mem.heap as int` | `int main(void) { return 0; }` | refuse bad alias "int" |
| duplicate-alias | `use mem.heap::mm_zalloc as heap_new<br>use mem.heap::mm_other as heap_new` | `int main(void) { return 0; }` | refuse alias heap_new is that of mem.heap::mm_zalloc |
| alias-matches-import | `use mem.other<br>use mem.heap::mm_zalloc as heap_new` | `int main(void) { return 0; }` | refuse alias heap_new is a function of mem.other |
| alias-matches-definition | `use mem.heap::mm_zalloc as heap_new` | `int heap_new(int n) { return n; } int main(void) { return 0; }` | refuse heap_new is the alias of mem.heap::mm_zalloc |
| unqualified-collision | `use mem.heap<br>use mem.other` | `int main(void) { return mm_zalloc(8); }` | refuse mm_zalloc exported by both mem.heap (mem/heap.cx:4) and mem.other (mem/other.cx:3) |
| macro-alias | `use mem.heap::LIMIT as CAP` | `int main(void) { return 0; }` | refuse LIMIT of mem.heap is a macro and takes no alias |

Use the `cx` spelling. Historical `unisa` pragmas are compatibility syntax, not the style for new source.

`cx check` warns when an exported function in a `.cx` file named on the command line exposes a private record type in its signature (B10).
Each such type is reported once per file, with the number of exported functions that use it. A pointer to a named private record may be
an opaque handle. Ordinary builds are unchanged.

### CX-M-2 Finding a module, and the form of the root table

A module name is looked up in the layers below. A name with dots stands for a path, one directory for each part:

1. a module that stands beside the unit with the `use`;
2. the module table in the `cx.toml` of the workspace;
3. packages: modules of `cx-pkgs` that `cx.lock` pins and the packages that `cxroot.tsv` maps are one layer;
4. modules of the standard library (`std`).

The next layer is asked only when the present one has nothing. One match in a layer is taken, and the search ends; a module of the same name
in a lower layer is no conflict. In a file name `-` and `_` count as equal. Two or more different files in one layer are refused with the
list of all of them: the order of a directory never decides, and the search does not go on to the next layer. When a module
really hides one of a lower layer, lint gives one hint with the path that was taken and all paths that are hidden. Two paths to the same file hide nothing;
they are treated as one only when their relative dependencies are the same, too.

The name `std` is reserved: `std` and `std.cx` mean the prelude that is always loaded, and no file is looked for; an unknown `std.*` is
refused. An ordinary name that the first three layers do not have is reported as not found; the prelude does not stand in for it.

The package map `cxroot.tsv`:

Only the nearest `cxroot.tsv` in the directories above is used; a name that it does not cover is not looked for in one further up. The first
line is `CXROOT1`. After it come `R<TAB>PREFIX<TAB>DIR`, `P<TAB>PREFIX<TAB>DIR`, comments that begin with `#`, and empty lines. `DIR` of an `R` line is relative to the table;
`DIR` of a `P` line is relative to `CX_PKGS` (not set or empty: `$HOME/repos/cx-pkgs`). In both, the longest prefix that ends at
a dot is taken, and the rest of the name becomes a path that ends in `.cx`. For an exact alias the mapped path is the file name without
its ending. `DIR` is not absolute, has no `/` at its end, and no part that is empty, `.` or `..`. A wrong line, or a prefix that applies twice, is an
error and is never skipped without a message. The code is in [`src/cxmod.c`](../src/cxmod.c).

A script outside the mapped tree needs a root table of its own and the files it names. With `deps/sys/fs.cx` and
`deps/text/text.cx` in the directory of the script:

```text
CXROOT1
R	sys	deps/sys
R	text	deps/text
```

The prefixes in use stand in [`cxroot.tsv`](../cxroot.tsv). A published table must not hold the path of a private checkout.

### CX-M-3 Host docking and layering

`dock` marks a host-interop boundary, not a runtime service or blanket permission to call libc. A `.cx` file, or a script with `#!` and `-run` in its first line, does not contain `#include`: the compiler and `cx check` refuse it with `CXM-include-in-cx`. It uses modules and the driver's implicit prelude; code that needs a C header is a C module, a `.c` file with `#pragma cx module` (see [C modules](../plans/c-modules.md)). The historical architecture places host ABI, libc, system calls and platform distinctions in a low-level layer. Higher layers are mechanisms, compiler/driver, and tools/applications. Depend downward; extensions use public library contracts, not compiler internals. Keep new platform choices out of ordinary product modules. See [repository rules](../AGENTS.md) for how cx applies these boundaries, and `cx-pkgs` for ownership of library sources. A file's physical location alone does not establish whether it belongs to the product build closure. Diagnostic `printf`/`fprintf` in a host tool is not a portable library dependency.

The planner accepts bare `dock` as a declaration; parser acceptance of a qualified `dock include` or `dock libc` does not prove a permission is enforced for every unit and target. P4 needs negative tests at those boundaries.

### CX-M-4 Imports, exports and extensions

A module lists its public names with `#pragma cx export NAME[, NAME...]`: functions, types (a typedef name, or a tag without its keyword), enum constants and macros. An object cannot be listed. The list is complete for functions; a type, an enum constant or a macro that is not listed is still visible to the files that use the module. A listed macro has one `#define`, outside `#if`, with no `#undef` after it, and every macro of the module that it uses is listed too. In a file that uses the module, a listed name comes before a macro of the same name that another module does not list; for a function this holds only if that other module has a list, and the file itself uses the module of the function and does not rename it. In a file that uses a module with a list, an unlisted macro of that module does not by itself make `#ifdef` or `defined` true, or `#ifndef` false. A macro of the file itself, of the command line (`-D`), of a module without a list, or one that another module lists comes before it. If the unlisted macro is still visible and no other definition of the name comes before it, it still expands, also in `#if NAME`. `#pragma pop_macro` gives such a macro back as it was: it stays one of its module. The macros of a module without a list are all public. Two modules used by one file may not list the same macro. In a file that has `use a as q`, the names in the body of a macro that it asks for as `q::M` are those of the module `a` first, listed or not: functions, types, enum constants, and `static` functions and objects. That includes names that `##` makes there, and holds for the macros of the module that the body uses; the arguments keep the meaning they have in the file, and a name that the module does not have is looked up in the file. If one of the parts that `##` joins comes from another module, the new name is one of that module only if it is public there; else the program is refused. That is so in the body of a macro of a module; a file that itself writes `q::G(r::K)` for `#define G(y) x##y` is refused, also if `r` lists `xK`, and writes `r::xK` instead. It is also refused if `##` makes the name of a macro that the module does not list, or if the body defines at file scope a name that the module has; there it can declare it, and inside a function it can define it. With a plain `use a` the file's own names go first, as in C. A symbol import must identify a listed name, or a type of a module without a list, not `*`; only a function takes an alias. The frozen refusal contracts distinguish malformed symbols, a missing export, and an undeclared call after a selective import. Do not substitute a generic compile failure for those negative tests. Unknown or malformed pragmas must be diagnosed. The frozen document's newer observations supersede its older summary: plain `export NAME` was accepted, but publication of every intended symbol and rejection of every invalid export were not fully qualified there. Check current planner behavior independently rather than using the frozen release number as evidence. A `static` function of a file comes before a function of the same name from a module or another file in the whole file, also where it is used above its declaration, as if it were declared above that use; if its declaration needs a type that is declared only below the use, the program is refused (`CXM-late-static`).

`#pragma cx use` may stand inside `#if`, before the first declaration of the file. It counts where every level around it holds for the target of the build; elsewhere the module is not looked for. These conditions ask only about the target: `0`, `1`, `!`, `&&`, `||`, parentheses, and `defined` of `__linux__`, `__APPLE__`, `_WIN32`, `__x86_64__`, `__aarch64__` and `__cx__`, unless the file, `-D` or `-U` changes them. Any other condition around `use` is refused with `CXM-use-cond-non-target`. The other module pragmas are refused inside `#if`.

Treat `export use MOD[::symbol]`, re-export aliases and `use PREFIX.*` as separate features requiring explicit conformance. The historical proposals included distinct refusals for an empty wildcard, re-exporting from outside a module or from the same module, and cycles. Invalid combinations such as `NAME::*` and `PREFIX.*::symbol` must not become accepted as a side effect of implementing another form. Replace old feature-refusal tests with positive and negative semantic tests when a form is intentionally implemented.

### CX-M-5 Derived interfaces and reproducibility

Use CXIF to inspect what the consumer sees. Derive interface declarations from the owning module; do not maintain another private declaration list by hand. Changes to compiler and host-bootstrap paths need the same planner semantics, including exact refusal cases. Check generated projections by regeneration and comparison where applicable; separately compare real executions of shared fixtures. The old three-source planner comparison was a historical migration mechanism, not a current command or proof that these paths are identical.

## CX-S: Safety and API contracts

### CX-S-1 Ownership and lifetime

This is C with checked interfaces, not a compiler-wide borrow checker or a proof of memory safety. Runtime handle checks and any implemented static refusal must be tested separately from proposed ownership effects (`returns_owner`, `consumes`, `borrows_*`, `region`). Expose functions, bounded caller buffers or opaque handles. Specify who closes each handle, whether a borrowed descriptor remains open, who owns a result on failure, and whether a handle can be reused after close. Avoid half-open resources on failed construction and release acquired resources on every path.

For the historical stream API, wrapping an fd borrowed it; creating a pipe pair owned both fds. Closed handles were rejected; slot generations were tested for 4,096 reallocations, not for wraparound. Operations mutating a running pipeline from one of its own stages were refused. The old `xs_item_set` could free caller data even on invalid input: treating failure as retention could double free. Do not use the historical behavior as a current contract without checking the pinned implementation.

### CX-S-2 Bounds and errors

Use sized writes, validate lengths before pointer arithmetic, and check the result before publication. New std APIs that report integer failure use `-1` and set `errno`. A legacy interface documented as returning `-errno` keeps that contract; do not read a stale global `errno` to reconstruct its error. For existence checks only `ENOENT` establishes absence; an inaccessible path or a component that is not a directory needs its own diagnosis. With `snprintf`-style functions, the count is the size that would have been written, excluding NUL. Check a negative return first; when destination capacity is positive and the count exceeds the remaining payload space, clamp the cursor to the final valid NUL slot, never advance by the unclamped count. Require verified capacity before issuing even a diagnostic write.

### CX-S-3 Processes, time and I/O

Pass an argument vector, not an interpolated command string. A shell, when deliberately invoked, must be explicit and must not interpret untrusted data as code. Use a monotonic clock for elapsed time and deadlines and wall-clock timestamps for persistence and interchange; do not compare monotonic values from unrelated clock domains. Bound both the number of retries and their shared deadline. Capture stdout and stderr separately when their contracts differ. A timeout is not proof that a child or its descendants are gone; confirm termination before reusing shared state. Historical process wrappers normalized timeouts to 124 and signals to `128 + signal`; confirm the exact wrapper contract before relying on either.

### CX-S-4 Standard library quick reference

The module names below identify the API families described in the frozen source. For exact declarations, ownership, bounds, and per-target support inspect [`std.lock.tsv`](../std.lock.tsv), the active module map and the pinned `cx-pkgs` source. Some names have moved or may not be available in a particular root; source presence and compilation are not behavior receipts. Prefer std first, then an extension, without importing compiler internals into applications.

| Task | Modules and API families |
|---|---|
| Files and paths | `sys.fs`: `sy_read_file`, `sy_write_atomic`, `sy_stat`, `sy_mkdir_all`, `sy_rename`, `sy_unlink`, `sy_open_read`, `sy_read`, `sy_write_all`, `sy_close`. Directory iteration uses `sy_dir_open`/`sy_dir_next`/`sy_dir_close`; check the return after the last entry. `path.path` offers lexical join, dirname, basename, extension and normalization. `stream.rw` supports line-at-a-time reading from fd adapters. |
| Processes and pipes | `sys.proc`: `sy_spawn_init`, `sy_proc_run`, `sy_proc_spawn`, `sy_proc_wait`, `sy_proc_try_wait`, `sy_proc_kill`, `sy_exit_code`, `sy_run`, `sy_spawn_pipe`, `sy_pipe`. Process-tree handling and separately captured streams are extension capabilities; check package ownership and timeout semantics. |
| Text and TSV | `text.text`, `text.iter`, `text.edit`, `text.conv`, `text.fmt`: bounded length and comparison, search, trim, line/split iteration by offset, replace, integer conversion and `tx_snprintf`. A TSV reader should count columns and distinguish comments from malformed rows. The frozen `tsvx.read` illustrates row iteration, named column lookup and field extraction; it is not a required package of the cx compiler. |
| Hashes, encoding and JSON | `sys.sha`, `crypto.sha256`, `text.codec`: hexadecimal SHA-256, incremental hashing, HMAC, hex and base64. The frozen text extensions describe CRC32, deflate/gzip, bounded UTF-8 and a strict RFC 8259 JSON parser with error offsets, tree access and escaping. A parser/escape function does not supply a complete serializer. |
| Memory | `mem.heap`: `mm_alloc`, `mm_zalloc`, `mm_grow`, `mm_free`, `mm_strdup`. `mem.bytes`: `mm_copy` with destination capacity. `mem.grow`, `mem.map` and arena APIs cover growable buffers, string-keyed maps and grouped release where supplied by the package. |
| Time and environment | `sys.time`: `sy_now_ms`, `sy_mono_ns`, `sy_sleep_ms` and deadline helpers. `sys.env`: environment query/default/update. UTC format/parse is not general timezone handling. |
| Networking and concurrency | Socket modules cover addresses, TCP/UDP, Unix-domain sockets and bounded send/receive. Typical probes use a loopback listener on an ephemeral port, then verify connection, send/receive and timeout separately. Poll wrappers wait on one or more descriptors. The historical loopback proof established listen/port/connect on Linux only; it did not verify all network behavior. |

Start a helper with a bounded file read, line iteration or argv-based child launch; use a generated table for enumerated facts and an atomic write for publication. The frozen guide did not establish portable regex, generic containers, threading or an asynchronous event loop, nor did it establish high-level HTTP/TLS merely because socket and crypto primitives existed. Its other API gaps (serialization, timezones, locale, floating point formatting, decompression) must be rechecked against the current compiler and packages; an old absence is not a current refusal. Record a minimal reproduction and a named target for missing capabilities, rather than replacing a bounded helper with an opaque shell pipeline or claiming unsupported behavior.

### CX-S-5 Worked example patterns (non-normative)

(1) **Sum a named TSV column.** Read the input through `sy_read_file` under a 1 MiB cap; take the named column from the header; skip only the documented comment and empty rows. For each data row, validate the field count and use `tx_to_i64` with base 10. Check accumulation for overflow and release the buffer. With values `3`, `4`, `5` and one comment the frozen fixture printed `rows=3 sum=12`. A nonexistent column and an invalid numeric field are errors, not zero-valued rows.

(2) **Replace a literal in several files.** For each bounded input, count non-overlapping matches with `tx_find`; reject an empty search pattern. Check the replacement capacity before allocation, then call `tx_replace`, verify the output and publish with `sy_write_atomic`. Report each unchanged or rewritten file and release both buffers. The frozen fixture had two files, one matching and one unchanged, and printed `files=2 changed=1`. Repository edits need the applicable before/after checks; this algorithm alone is not a commit tool.

(3) **Run with a deadline and print a digest.** Import `sys.proc`, `sys.time`, `sys.sha`; initialize a `sy_spawn_t` with `sy_spawn_init`, use program argv and a process group, set `deadline_ms`, and call `sy_proc_run`. Inspect both launch status and `sy_exit_code`. Independently verify `sy_sha256_hex("abc", 3, hex)` begins `ba7816bf8f01cfea`. The frozen Linux probe with a 300 ms deadline on a long-running process printed `timed_out=1 code=124`; a child exiting 7 under a 3,000 ms deadline printed `timed_out=0 code=7`. Use the current process implementation and check cleanup separately when rerunning the example.

### CX-S-6 Conformance and stability

API inventory entries should distinguish exported, proposed and aliased names, compatibility policy, and implemented, named refusal or unverified behavior for every target. A proposed API is not callable and an alias is not a second independent guarantee. Regenerate interface and API views after an effective surface change. Pin package provenance rather than editing a generated or vendored copy. A tool, test or source change must leave assertions and deadlines at least as strong; compile-only evidence, a named refusal and executed behavior are distinct. Do not carry frozen counts or stability labels forward as current facts. For execution and release procedure use the [process guides](../plans/process/).

### Platform ABI

All cx targets use the unified LP64 data model (`sizeof(long) == 8`, `sizeof(void *) == 8`). On Windows targets (`win/x86_64`, `win/arm64`), bitfield layout follows Microsoft rules (matching MSVC and MinGW `-mms-bitfields`), while `long` remains 64-bit LP64; structs containing `long` bitfields are therefore not guaranteed ABI-compatible with MSVC or MinGW LLP64 layouts.

### `long double` Platform ABI

| Targets | Representation | `sizeof(long double)` | `_Alignof(long double)` |
|---|---|---:|---:|
| `linux-x86_64`, `macos-x86_64`, `windows-x86_64` (MinGW ref) | x87 80-bit extended | 16 | 16 |
| `linux-arm64` | IEEE binary128 | 16 | 16 |
| `macos-arm64`, `windows-arm64` | IEEE binary64 | 8 | 8 |
