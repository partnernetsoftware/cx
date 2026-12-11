# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`v0.5.108 g3`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm)

| Tool | Cold (ms) | Warm (ms) |
|---|---:|---:|
| cx -run | 2.6 | 0.6 |
| python3 | 21.3 | 16.6 |
| node | 44.9 | 34.8 |
| bun | 0.9 | 1.0 |

## D5: Compile Speed (`bench/fib.c`)

| Compiler | Compile (ms) |
|---|---:|
| cx | 9.8 |
| gcc -O0 | 49.3 |
| gcc -O2 | 88.6 |
| clang -O2 | 132.1 |
| tcc | MISSING |

## D6: Benchmark Runtime

| Benchmark | cx (ms) | gcc -O2 (ms) |
|---|---:|---:|
| bench/fib.c | 163.2 | 42.3 |
| bench/sieve.c | 1676.0 | 1139.7 |

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=56, partial=8, refused=8)
