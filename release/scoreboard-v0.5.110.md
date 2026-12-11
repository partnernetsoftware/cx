# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`v0.5.110 g3`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm, median-of-3)

| Tool | Cold (ms) | Warm median-of-3 (ms) |
|---|---:|---:|
| cx -run | 2.8 | 0.6 |
| python3 | 14.8 | 14.5 |
| node | 31.5 | 36.7 |
| bun | 0.9 | 1.0 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 7.9 |
| gcc -O0 | 49.7 |
| gcc -O2 | 81.4 |
| clang -O2 | 114.2 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 192.0 | 55.6 |
| bench/sieve.c | 1736.8 | 1139.2 |
| bench/hash.c | 1422.2 | 406.0 |
| bench/matmul.c | 463.1 | 104.7 |
| bench/qsort.c | 3521.0 | 888.7 |

## D12: cx Self-Compile and Binary Size

- cx binary size (bytes): 2321211 (`v0.5.110 g3`)

| cx self-compile `-O2` median-of-3 (ms) | Last self-compiled binary (bytes) |
|---:|---:|
| 943.4 | 2321211 |

Size breakdown of the measured cx binary: 

```text
SIZE_BREAKDOWN format=elf total=2321211 text=0 rodata=0 data=0 bss=0 embedded_std=0 tables=0 debug=0 unaccounted=2321211 memory_only_bss=67108864 packed_unaccounted=0 mixed_load_unaccounted=2321091
```

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=59, partial=5, refused=8)
