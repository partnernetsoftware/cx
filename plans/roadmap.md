# cx Release Roadmap (v0.5.115 -> v0.5.120)

Maintained by: `2:agy-pm` (updated after every release; aligned with `plans/north-star.md` D1-D12, `plans/p5-tape-ir-design.md`, `plans/p7-safety-design.md`, `plans/p8-cxc-container.md`, `plans/quality-next.md`, `plans/reuse-design.md`, and `plans/test-strategy.md`).

Last updated: 2026-12-11 (v0.5.115 in flight; post-v0.5.114 release).

## 1. Horizon Overview (v0.5.115 -> v0.5.120)

| Track | v0.5.115 | v0.5.116 | v0.5.117 | v0.5.118 -> v0.5.120 |
|---|---|---|---|---|
| **Theme A / Tooling & CI** | 5/5 workflows 0 violations (genuine `.cx`), `cx.com --install` native ELF, `RULE_GATES 9/9` (0 gaps), Gate #38 `cx-lint` + Gate #39 devtools, Windows LP64 `DIFF_ORACLE` `18->2`, `C99_CONFORM 262=242+20+0` | Maintain 0-gap rules & 0-interpreter ratchet | Ongoing | Ongoing |
| **nn-arm (P6)** | N1 expanded audit (C99 262 + `DIFF_ORACLE` full) | `cx-nn.com` experimental independent asset (installs to `~/.local/share/cx-nn/vX/`, owner: `2:agy0`) | N2/N3 parity expansion | Neural lower integration |
| **P5 Tape IR** | Prepare T2/T4 parity prerequisites | T2 `>= 80%` `DIFF_ORACLE` + T4 SSA regalloc pilot | T3 default backend switch gate (`100%` 6-target parity + `<= 10%` bench medians) | Retire legacy x64/ARM64 codegen (D12 size reclamation) |
| **P7 Safety** | `plans/p7-safety-design.md` Sec 9 (module boundaries) | `S3-REGION`/`S3-CLEANUP` + compiler self-dogfooding (`--check`) | Full S3 static safety suite | Formal safety audit |
| **P8 CXC Container** | Design frozen (`plans/p8-cxc-container.md`) | S1 container MVP (parallel with Q1/Q2) | S2 + R6 reuse | Production container runtime |
| **Quality Q1-Q7 (`plans/quality-next.md`)** | Design frozen | Q1/Q2 (parallel with P8 S1), Q4 scoreboard, Q5 ongoing | Q5 ongoing | Q3/Q7/Q6 after P5 T3 |
| **Reuse R1-R7 (`plans/reuse-design.md`)** | Design frozen + R1 interim rule effective immediately | R1 metrics & R3 | R2 & R4 | R5 w/ P5 T4, R6 w/ P8 S2, R7 w/ Q7 |
| **P9 libc Bridge (`plans/p9-libc-bridge.md`)** | Design frozen (Sec 1-8) | S1 Linux + macOS system libc bridge (`--libc=cx-mini` reserved) | S2 Windows + `-run` `dlsym` | S3 retire `cx_libc_gen`; backlog: `--libc=cx-mini` embedded after P5 T4 & P9 S3 |

## 2. Per-Release Key Slices

### v0.5.115 (In Flight)
- **Theme**: Zero-Shell Genuine `.cx` CI & Tooling + `RULE_GATES 9/9` + `cx.com --install` Native ELF + Windows `DIFF_ORACLE 18->2` + `C99_CONFORM 262`
- **Key Slices**: 5/5 workflows `<= 3` lines & 0 shell/control-flow violations; Gate #38 `cx-lint` + Gate #39 devtools; N1 expanded audit; doc archival plan; C99 varargs/macro-paste fixes.

### v0.5.116
- **Theme**: `cx-nn.com` Experimental Asset + P8 CXC Container (S1) + Quality Q1/Q2/Q4 + Reuse R1/R3 + P5 T2/T4 Pilot
- **Key Slices**: Ship `cx-nn.com` experimental asset (`~/.local/share/cx-nn/vX/`, owner `2:agy0`); P8 S1 (`plans/p8-cxc-container.md`); Q1/Q2 + Q4 scoreboard (`plans/quality-next.md`); R1 metrics & R3 (`plans/reuse-design.md`); P7 S3 compiler self-dogfooding.

### v0.5.117
- **Theme**: P5 T3 Default Backend Switch Gate + Reuse R2/R4 + P8 S2
- **Key Slices**: Prove `--via-tape` `100%` 6-target parity + `<= 10%` bench medians; R2 & R4 shared parser/helper consolidation; P8 S2.

### v0.5.118 -> v0.5.120
- **Theme**: Legacy Codegen Retirement (D12 Reclamation) + Q3/Q6/Q7 + R5/R6/R7
- **Key Slices**: Retire legacy x64/ARM64 codegen after P5 T3; land Q3/Q6/Q7 and R5/R6/R7; full C99/POSIX scoreboard push.
