# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`v0.5.106 g3`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm)

| Tool | Cold (ms) | Warm (ms) |
|---|---:|---:|
| cx -run | 5.8 | 0.6 |
| python3 | 19.3 | 17.0 |
| node | 35.6 | 35.9 |
| bun | 0.9 | 0.7 |

## D5: Compile Speed (`bench/fib.c`)

| Compiler | Compile (ms) |
|---|---:|
| cx | 10.4 |
| gcc -O0 | 48.2 |
| gcc -O2 | 85.3 |
| clang -O2 | 110.4 |
| tcc | MISSING |

## D6: Benchmark Runtime

| Benchmark | cx (ms) | gcc -O2 (ms) |
|---|---:|---:|
| bench/fib.c | 227.1 | 35.6 |
| bench/sieve.c | 1819.6 | 1126.2 |

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=51, partial=13, refused=8)
