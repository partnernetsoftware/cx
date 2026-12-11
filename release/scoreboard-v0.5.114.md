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
| cx -run | 12.2 | 9.7 |
| python3 | 22.3 | 15.3 |
| node | 38.3 | 40.4 |
| bun | 1.0 | 0.8 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 18.6 |
| gcc -O0 | 55.9 |
| gcc -O2 | 91.7 |
| clang -O2 | 120.4 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 179.4 | 40.4 |
| bench/sieve.c | 1781.0 | 1107.7 |
| bench/hash.c | 1347.2 | 390.2 |
| bench/matmul.c | 510.5 | 100.8 |
| bench/qsort.c | 3307.1 | 867.1 |

## D12: cx Self-Compile and Binary Size

- cx binary size (bytes): 12110960 (`/home/devali/.local/bin/cx`)

| cx self-compile `-O2` median-of-3 (ms) | Last self-compiled binary (bytes) |
|---:|---:|
| 1496.8 | 2416182 |

Size breakdown of the measured cx binary: 

```text
SIZE_BREAKDOWN format=ape total=12110960 text=2377216 rodata=0 data=1536 bss=0 embedded_std=0 tables=0 debug=0 unaccounted=9732208 memory_only_bss=33554432 packed_unaccounted=9725521 mixed_load_unaccounted=0
```

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=61, partial=4, refused=7)
