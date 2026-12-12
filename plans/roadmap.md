# cx Release Roadmap (v0.5.116 -> v0.5.120)

Maintained by `2:agy-pm`. See [North Star](north-star.md), [P5](p5-tape-ir-design.md),
[P7](p7-safety-design.md), [P8](p8-cxc-container.md), [P9](p9-libc-bridge.md),
[Quality](quality-next.md), [Reuse](reuse-design.md), and [Test strategy](test-strategy.md).

Latest public release: [v0.5.115](../release/notes-v0.5.115.md). A held draft or a successful
prototype is not a release deliverable; a milestone depends on its acceptance evidence, not on
the version number.

## v0.5.116: freeze with the wrong values found during the freeze fixed

- Landed: Wave 2 (native x64 pointer fixes, four-lane pointer matrix, stage-diff and
  cross-compile gates, native spec receipts), the first x64 Tape T4 slice (default backend
  unchanged), hierarchical module lookup (#677-r2) with real-corpus 28/28, implicit function
  declarations refused.
- Must be fixed before release (each with new commit evidence): #691 (pointers cut to 32 bits on macOS), #692 (narrow integer returns on
  Windows), octal and hex escapes in static initializers, `-D`/`-U` ignored, a 2x compile-time
  slowdown (embedded libc decompression), and unaligned static arrays on x86_64 (unreleased).
- Known issues for the public wrong values go into every affected release from native
  history probes. P8 is design-only; P9 S1 is not in this release.

## v0.5.117: find wrong values before the freeze, then P9 S1

Tonight's late findings share one cause: the checks existed but did not run on every push.

1. **Wave 0, nets first.** Compile-time instruction counts in CI (fail at +5% against the last
   release); a nightly workflow that runs every `full`-scope gate; cx-pkgs CI runs `check-all`
   (37 failures on main at 40a7918, triaged, baselined with reasons, only shrinking); cx-pkgs `check-all` with
   the candidate compiler is a cx release gate; a backend-parity gate (x86_64, arm64 and Tape give
   byte-identical output for every case).
2. **Wave 1, sealed patches.** #693 (x64 refusals), #695 (Windows long double), ARM64 far
   branches, the Win32 directory-scan exception, tool declarations.
3. **Families, red first, both backends and Tape.** Static initializers (function-local static
   arrays, address constants, record arrays sized by initializer, `sizeof` extents in typedefs);
   object alignment; identifier and macro-name length; command-line options in every mode.
4. **Command line.** One option fact table drives parsing and `--help` for `cx.com`, `cx-nn.com`
   and the host drivers; `cli-compat` gate against gcc and the previous release.
5. **P9 S1.** Table-driven Linux and macOS imports per the signed schema; step 2 (std/sys
   migration) only after native evidence on four targets. Linux default unchanged until S3.
6. **Honesty.** README version from `VERSION`; std `api.tsv` test column states real coverage;
   NO_TEST_SHRINK compares case keys; release workflow publishes only after sign-off.

Release gates added: nightly full run green on the freeze commit; no new cx-pkgs `check-all`
failures; compile instruction count within 5% of v0.5.116; backend parity green on six targets.

## v0.5.118: expand after S1 acceptance

- P9 S2: Windows UCRT forwarding, in-process `-run` binding and D4/D5 measurements.
- P8 S1 Linux CXC packer and loader; S2 (macOS) only after S1 is accepted.
- Remove the Win32 directory-scan exception (expires in this release).

## v0.5.119: Linux default decision

- P9 S3: switch Linux to the system libc only after cross-target behaviour and fallback checks;
  retire `cx_libc_gen.cx` when its callers and embedded inputs are gone.
- P5 T3 (Tape as the default path) when its parity and performance gates pass.

## v0.5.120: architecture follow-through

- Retire the legacy code generator only after P5 T3; continue Q3/Q6/Q7 and R5/R6/R7.
- P8 S3 needs native coverage and real-user evidence before CXC replaces APE.
