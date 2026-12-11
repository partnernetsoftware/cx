# Abstraction and reuse in cx.com: source and executable (cc, 2026-12-11 23:00)

Evidence base: origin/v0.5.115.

## Findings

1. **Parsing is spread over four places.**
   - `src/cx_codegen_x86_64.cx` (817 KB) is a fused one-pass compiler. It has about 35
     parse/eat/decl/type functions of its own.
   - `src/cx_codegen_arm64.cx` (317 KB) repeats the same job: `eat_ch`, `eat_kw`, `find_struct`,
     `find_enum`, `read_string`, `comma_expr`, `offsetof`, `vla_*`, and others.
   - `src/cx_frontend.cx` (10 KB, 19 functions) and `src/cx_tape_front.cx` (65 KB, 34 functions) are
     two more front ends.
   - 33 function names are defined in both backends.
   - This duplication is the root of today's repeated CI reds: arm64 accepts less than x86_64
     (struct flock, timespec, enum cap, vfprintf). Every C feature is implemented once per backend,
     so the two drift.
2. **Per-architecture copies of portable runtime code.**
   - `cx_math_runtime` (8.4 KB) versus `cx_arm_math_runtime` (12.3 KB);
   - `cx_trig_runtime` (1.6 KB) versus `cx_arm_trig_runtime` (2.5 KB).
3. **Object-format knowledge leaks into backends.**
   - `cx_elf64`, `cx_macho` and `cx_pe64` exist, yet the backends still hold format-specific code
     (11 and 6 sites), for example `cx_pe64_set_imports` defined in both.
4. **libc is embedded as C source strings and recompiled for every user program.**
   - `cx_libc_gen.cx` is 140 KB of string literals.
   - Each APE slice carries all of it plus all six emitters, and stores it four times.
5. **The module system is still C.** `cxmod.c` (140 KB) is the largest non-cx file in the compiler.

## Proposals (each with a metric)

### R1. One front end, one typed IR
- Parse and type-check once, into tape (P5). Backends consume tape only.
- Metric: parse, decl and type functions outside the front end, ratcheted to 0. The 33 names
  duplicated across backends go to 0.
- This is P5's real goal. The metric makes progress visible per version instead of only at T3, and it
  also delivers Q1 (backend never rejects).
- Interim rule: any C feature fix lands in the shared front end (or the shared helper module), never
  in one backend. A fix that touches only one backend's parsing needs a written reason.

### R2. Portable runtime in one place
- Write math, trig and float-format runtime once as portable `.cx` in cx-pkgs std. Keep per-arch asm
  only for measured hot paths, with the C reference as oracle.
- Metric: per-arch runtime duplicates go to 0.

### R3. Object writers and a single linker
- All ELF, Mach-O and PE knowledge lives in `cx_elf64`, `cx_macho` and `cx_pe64`, plus one shared
  linker and relocation module. Backends emit sections and relocations only.
- Metric: format-specific identifiers in backend files go to 0.
- This is also the base that P8 (CXC) and Q3 (debug line tables) build on.

### R4. Precompiled std, not source strings
- Build the std/libc modules once per target at compiler build time, into tape or object blobs keyed
  by the std.lock commit. User compiles link them; they do not reparse 140 KB of C.
- Expected gains: `-run` cold start, D5 compile time, and slice size.
- Metric: libc parse time per user compile goes to 0, with D4/D5 measured before and after.

### R5. Shared machine description for both arms
- The nn arm already has instruction-selection and encoding fact tables (`nn/weights/gold/isel.tsv`,
  `enc.tsv`, `regmap.tsv`, `opinfo.tsv`).
- The logic arm's tape lowerings should be generated from the same fact tables:
  facts -> generator with `--check` -> lowering tables. The shared encoders already in
  `cx_asm_x86_64.cx` and `cx_asm_arm64.cx` become generated, not hand-written.
- The two arms then cross-check each other on the same machine description, which is the original
  dual-arm idea.

### R6. Executable layout without duplication
- In the CXC container (P8), shared, target-independent payloads are stored once as container
  sections: precompiled std, API and contract tables, and later nn weights. Slices hold only machine
  code.
- Consider a host-only slice (front end + host lowering) plus optional cross-target lowering sections,
  so the common case loads less.
- Metric: bytes per slice and container bytes, reported in D12.

### R7. Self-host the module system
- Rewrite `cxmod.c` as `.cx` modules. This is the last large C file. Do it together with Q7 (module
  compile cache), since both touch the same code.

## Order
1. **R1 interim rule:** start now. It costs nothing and stops the drift.
2. **R1 metric and R3:** v0.5.116, together with Q1/Q2.
3. **R2 and R4:** v0.5.117.
4. **R5:** with P5 T4.
5. **R6:** with P8 S2+.
6. **R7:** with Q7 after P5 T3.
