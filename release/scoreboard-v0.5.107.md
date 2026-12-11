# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`v0.5.107 g3`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm)

| Tool | Cold (ms) | Warm (ms) |
|---|---:|---:|
| cx -run | 2.7 | 0.4 |
| python3 | 18.2 | 17.1 |
| node | 34.5 | 33.1 |
| bun | 1.0 | 0.7 |

## D5: Compile Speed (`bench/fib.c`)

| Compiler | Compile (ms) |
|---|---:|
| cx | 7.8 |
| gcc -O0 | 45.1 |
| gcc -O2 | 78.5 |
| clang -O2 | 110.1 |
| tcc | MISSING |

## D6: Benchmark Runtime

| Benchmark | cx (ms) | gcc -O2 (ms) |
|---|---:|---:|
| bench/fib.c | 223.0 | 36.0 |
| bench/sieve.c | 1525.8 | 1110.3 |

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=55, partial=9, refused=8)
