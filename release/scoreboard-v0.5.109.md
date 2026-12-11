# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`v0.5.109 g3`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm, median-of-3)

| Tool | Cold (ms) | Warm median-of-3 (ms) |
|---|---:|---:|
| cx -run | 3.3 | 0.6 |
| python3 | 18.1 | 21.2 |
| node | 39.9 | 35.3 |
| bun | 1.0 | 0.8 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 7.1 |
| gcc -O0 | 46.3 |
| gcc -O2 | 93.8 |
| clang -O2 | 111.9 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 167.6 | 63.2 |
| bench/sieve.c | 1714.3 | 1185.6 |
| bench/hash.c | 1299.3 | 389.5 |
| bench/matmul.c | 643.0 | 101.7 |
| bench/qsort.c | 3532.5 | 857.9 |

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=57, partial=7, refused=8)
