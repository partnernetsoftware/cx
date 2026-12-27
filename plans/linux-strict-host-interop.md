# S3: strict Linux host interoperation (O-1 on lnx/x86_64)

## Status

| Field | Value |
|---|---|
| Scope | lnx/x86_64 output of both backends; `tools/check-abi-call-matrix.cx` strict on Linux; `tools/check-linux-sysv-boundary.cx` |
| Target | v0.5.143 (`facts/o1-host-observed.tsv` row `lnx/x86_64 OBSERVED_RED`, final renewal to v0.5.144) |
| Result | strict `O1_ABI PASS` on Linux; the `lnx/x86_64` row is removed and `--linux-base` is gone |

## 1. Before

- Linux output was a static ELF on both backends. The O-1 `host-bidirectional` case loads a separately
  compiled `.so` with `dlopen`/`dlsym`; both backends refused at link time (`cx: x86_64 unresolved
  symbol: dlopen`, `REFUSE x64-lower: unresolved branch target dlopen`), which `--linux-base` accepted as
  `OBSERVED_RED`.
- Bringing the dynamic image up showed the real gap: neither backend followed the SysV x86-64 calling
  convention at a function-pointer boundary.
  - Default backend: a float argument went in xmm0 as binary64; a CX function read floating parameters
    from the integer registers.
  - Tape: pointer calls and pointer values used the Tape convention.
  Calls between CX functions agree with each other, so the three-way base matrix stayed green.

## 2. Dynamic image (both backends)

- **Trigger.** A program whose source names `dlopen` or `dlsym` (the dynamic loader) is written as a
  dynamically linked `ET_EXEC`. Every other program keeps the static image byte for byte.
- **Imports.** `dlopen`, `dlsym`, `dlclose` and `dlerror` only. Each gets a thunk that aligns the stack
  and calls through its GOT slot: CX call sites do not keep 16-byte alignment, and glibc uses `movaps`.
  - The default backend thunk is `push rbp; mov rbp, rsp; and rsp, -16; call [rip+GOT]; leave; ret`.
  - The Tape shim also moves the Tape argument registers to SysV registers and keeps Tape r9.
  - The GOT slots go at the end of `.bss`. ld.so binds every slot before the entry: `R_X86_64_GLOB_DAT`,
    `DT_BIND_NOW`, `DF_1_NOW`. There is no PLT and no lazy binding.
- **Tables.** One writer serves both backends: `tape_elf_dyn_*` in `src/cx_tape_codec.cx`. The table area
  sits at the end of the code (mapped r-x) and holds:
  - five program headers (`PT_PHDR`, `PT_INTERP`, the two `PT_LOAD`s, `PT_DYNAMIC`), so that
    `AT_PHDR` (base + `e_phoff`) is mapped;
  - the interpreter `/lib64/ld-linux-x86-64.so.2`;
  - `DT_NEEDED libc.so.6` (glibc 2.34 and later carry `dl*` in libc);
  - `.dynsym`, `.dynstr`, an empty `DT_HASH` and `.rela.dyn`.
- **Entry.** The CX entry runs as before; ld.so has initialised libc (TLS, its own start-up) before it.
  The CX runtime keeps its own heap, stdio and descriptors (raw syscalls, no `brk`).

## 3. SysV boundary (only in a program that loads host libraries)

- **Pointer values** are SysV entries of CX functions:
  - default backend: `__cxsve.<function>`, headed `CXSV` + body offset;
  - Tape: `__cxsve.<shape>.<label>`.
  An entry spills the argument registers and builds the CX slots (Tape: the argument block with r9) by
  class: INTEGER from rdi..r9, SSE from xmm0-xmm7 (a float widened where CX keeps binary64), the rest from
  the caller's stack.
  - A record of up to 16 bytes arrives by eightbyte. It is stored to the entry's frame and passed by
    address. A memory-class record is passed at its address on the caller's stack.
  - A record result goes back by eightbyte in rax/rdx/xmm0/xmm1, or through the hidden pointer, which is
    returned in rax.
- **Pointer calls** go through a bridge per call shape:
  - default backend: `__cx_svb.<shape>`;
  - Tape: `__cxsvs.<shape>`.
  The bridge moves the CX argument slots into SysV registers by class:
  - floats are narrowed to binary32;
  - variadic calls get `al` = the vector registers used;
  - records travel by eightbyte when all of their eightbytes fit, otherwise on the stack;
  - a hidden pointer is passed for memory-class results.
  In the default backend a target inside `[__cxsv.lo, __cxsv.hi)` that is headed `CXSV` is called at its
  body directly, so calls between CX functions keep the CX convention.
- **Shape letters:** `i` INTEGER, `d` double, `f` float, `S<size><class per eightbyte>` a record of up to
  16 bytes (class `s` SSE, `i` INTEGER, `n` padding only), `M`, `L` or `X<size>` (3, 5 or 7 hexadecimal
  digits) a record in memory, after an `a` when it is 16-byte aligned. The result letter comes first: `v`, `d`, `f` or a record letter.

## 4. Limits

- **Variadic CX callbacks are refused.** Passing a variadic CX function as an argument of a pointer call
  in such a program fails with `cx: CXM-sysv-variadic-callback: <name> is variadic and cannot be called
  from host code`, on both backends.
  - Why: a SysV caller passes variadic arguments by class (INTEGER and SSE registers apart), while CX
    reads them by slot. No entry is generated for variadic functions.
  - Unaffected: CX's own direct and pointer calls of variadic functions.
- **Long double** has no SysV shape. Such pointers and calls stay in the Tape convention, which host code
  cannot reach; the default backend refuses long double through pointers as before.
- **Libc and platforms.** Only glibc is covered, on x86-64 (both backends) and AArch64 (Tape, section 6).
  musl is not wired.
- **lnx/arm64 default backend refuses dynamic loading** (2:cc, v0.5.146: Tape only). References to
  `dlopen` or `dlsym` in function bodies or initializers (not file-scope prototypes, comments or strings)
  fail before code generation with `cx: CXM-dynamic-elf-target: target=lnx/arm64 symbol=<name>: dynamic
  loading needs a dynamic ELF, written for lnx/x86_64 and by Tape for lnx/arm64; use --via-tape`, and write
  no output. Other lnx/arm64 programs are unchanged. `facts/backend-split.tsv` lists `sys.dlcall` on
  lnx/arm64 as a Tape-only split.
- **Threads.** Signal handlers and threads created by the CX runtime set their own TLS. Host library code
  must run on the main thread.

## 5. Tests and gates

- `tools/check-abi-call-matrix.cx CX` is strict on Linux, as on Windows: 24 SysV rows on both backends
  plus `host-bidirectional` in both directions. The `--linux-base` mode and the `OBSERVED_RED` path are
  removed. `facts/o1-host-observed.tsv` keeps only its header, which the freeze check still reads.
- `tools/check-linux-sysv-boundary.cx CX` (gate `linux-sysv-boundary`, Linux Behavioural):
  - 18 cases of `tests/linux-sysv-boundary-caller.c` against `tests/linux-sysv-boundary-lib.c`, with the
    reference compiler's build of the same caller as oracle. The cases cover:
    - float, double and mixed INTEGER/SSE order;
    - variadic double and mixed;
    - records of two floats and of float + int, as arguments and results, in both directions;
    - `hc3-float-arg`, `hc3-callback-double` and `hc3-callback-float`.
  - Negative control: `tests/linux-sysv-boundary-variadic.c` must be refused on both backends.
  - lnx/arm64: the same caller must be refused with `CXM-dynamic-elf-target` on both backends, and
    `tests/linux-dynamic-elf-mention.c` (the loader named only in a comment and a string) must still build.
- Mutants killed by it:
  - `sysv-bridge-float-not-narrowed`;
  - `sysv-entry-float-not-widened`;
  - `tape-sysv-stub-sse-one-register`;
  - `elf-dyn-got-slot-zero`;
  - `a64-hfa-as-integer-record` (13 lnx/arm64 cases differ);
  - `a64-bridge-stack-slot-shifted` (`to-host-spill` differs).

## 6. lnx/arm64 (Tape only, v0.5.146)

- **Image.** The same trigger and table writer as section 2 (`tape_elf_dyn_arm64` selects
  `/lib/ld-linux-aarch64.so.1` and `R_AARCH64_GLOB_DAT`). Each loader import is an AAPCS64 shim: Tape
  r0..r2 (x19..x21) to x0..x2, `adrp`/`ldr` of its GOT slot at the end of `.bss`, `blr`, x0 to x19.
- **Boundary.** Pointer values are `__cxsve.<shape>.<label>`, pointer calls go through `__cxsvs.<shape>`,
  with AAPCS64 shapes: `i`, `d`, `f`, `H<n><f|d>` a homogeneous floating aggregate of one to four members
  (in v registers), `S<size>` any other record of up to 16 bytes (in x registers), `M<size>` a larger
  record (the caller's copy passed by reference; a result through x8). An argument that does not fit
  the eight x or eight v registers goes to the stack by eightbyte (an aggregate exhausts its register
  class). Variadic arguments follow the same rules (Linux AAPCS64). Records aligned above 8 and long
  double have no shape and stay in the Tape convention.
  - The entry saves x19..x28 and d8..d15, spills x0..x8 and d0..d7, builds the Tape argument block and
    returns by class. The host keeps x19..x28, so the bridge needs no Tape register saves.
- **Tests.** `tools/check-linux-sysv-boundary.cx` runs the 18 cases of section 5 and the 25 AAPCS64 cases
  of `tests/linux-a64-boundary-caller.c` against `tests/linux-a64-boundary-lib.c` (aggregates of three
  and four members, a 12-byte record, a 24-byte record, arguments past the registers in both directions,
  a data symbol, `libm.so.6` with `cbrt`, `lgamma` and its `signgam`, `dlclose`, a missing symbol)
  against the aarch64 reference compiler: natively on an arm64 Linux host (Behavioural `linux-arm64`), else
  under qemu-aarch64 with `QEMU_LD_PREFIX` (Linux x86_64 prepush). It also requires the variadic callback
  refusal on Tape, the default backend refusal of both callers with no output, and the loader-mention
  control on both backends.

## 7. Machine code that the program writes (Tape, both Linux targets)

- **Trigger.** `fe_maps_code` in `src/cx_tape_front.cx`: a call of `mmap` or `mprotect` (also with `__`) whose
  protection is not plainly a constant without `PROT_EXEC`. A variable, a parameter or an expression counts.
  Comments, strings, members and declarations do not. A declaration has the
  name after a type (`int mprotect(`, `void *mmap(`). What is unclear counts as a call. The image stays static;
  every other program keeps its image byte for byte.
  A program that also has code in `section(".text")` follows this section. One that names `dlopen` or `dlsym` does not.
- **Boundary.** That of sections 3 and 6: pointer values are entries, pointer calls go through the bridge. A record
  passed to a variadic function pointer goes through it as well.
- **Functions that have no such convention.** Variadic functions, and those with a record without a shape or a shape
  of more than 42 letters. Foreign code cannot call them, and no argument check can find them all: the value may pass
  through a variable, a table, a record or an integer. So the value itself is a guard, `__cxsvr.<n>.<label>`.
  - Foreign code that calls the guard stops the program with status 125 and `cx: machine code called a function that
    has no C calling convention at function <name>`. To pass such a function on without a call is no error.
  - Code of the program that calls it reads the word before the guard, the distance to the function. The guards are
    the code between `__cx_sv_raw` and `__cx_sv_end`.
  - A function has one guard, so its values compare equal.
- **Calls that have no such convention.** Long double, a record without a shape, or a shape of more than 42 letters.
  The target may be a function of the program, so they are not refused. A target that is no guard stops the program
  with status 125 and `cx: machine code called without a C calling convention at <file>:<line>`.
- **Long names.** A name too long for an entry gets the short label `__svf<n>`.
- **Limits.** Memory made executable in another way, as with a raw `__syscall6`, and code that the program did not map,
  such as a function of the vDSO, are not covered.
- **Test.** `tools/check-mapped-code-calls.cx` (gate `mapped-code-calls`) with `tests/mapped-code-calls.c`.
