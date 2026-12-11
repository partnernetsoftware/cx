# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`cx`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm, median-of-3)

| Tool | Cold (ms) | Warm median-of-3 (ms) |
|---|---:|---:|
| cx -run | 27.5 | 12.7 |
| python3 | 20.1 | 20.0 |
| node | 43.5 | 63.1 |
| bun | 0.9 | 0.7 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 18.9 |
| gcc -O0 | 55.0 |
| gcc -O2 | 112.2 |
| clang -O2 | 143.3 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 279.8 | 85.9 |
| bench/sieve.c | 2625.5 | 1334.7 |
| bench/hash.c | 1986.7 | 586.0 |
| bench/matmul.c | 1258.4 | 169.7 |
| bench/qsort.c | 4161.7 | 944.0 |

## D12: cx Self-Compile and Binary Size

- cx binary size (bytes): 11879392 (`/home/devali/.local/bin/cx`)

| cx self-compile `-O2` median-of-3 (ms) | Last self-compiled binary (bytes) |
|---:|---:|
| 1682.1 | 2412497 |

Size breakdown of the measured cx binary: FAIL (invalid size breakdown summary).

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=61, partial=4, refused=7)
