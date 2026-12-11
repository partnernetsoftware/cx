# CX North Star Scoreboard

## Local Toolchain Inventory

| Tool | Status |
|---|---|
| cx (`v0.5.111 g3`) | PRESENT |
| gcc | PRESENT |
| clang | PRESENT |
| tcc | MISSING |
| python3 | PRESENT |
| node | PRESENT |
| bun | PRESENT |

## D4: Script Startup (`-run` cold / warm, median-of-3)

| Tool | Cold (ms) | Warm median-of-3 (ms) |
|---|---:|---:|
| cx -run | 2.7 | 0.8 |
| python3 | 24.9 | 20.0 |
| node | 98.6 | 65.9 |
| bun | 0.9 | 1.1 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 7.0 |
| gcc -O0 | 79.2 |
| gcc -O2 | 115.8 |
| clang -O2 | 122.4 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 255.1 | 88.2 |
| bench/sieve.c | 2596.3 | 1274.2 |
| bench/hash.c | 2202.9 | 678.7 |
| bench/matmul.c | 852.3 | 199.7 |
| bench/qsort.c | 4980.0 | 945.1 |

## D12: cx Self-Compile and Binary Size

- cx binary size (bytes): 2349065 (`v0.5.111 g3`)

| cx self-compile `-O2` median-of-3 (ms) | Last self-compiled binary (bytes) |
|---:|---:|
| 919.3 | 2349065 |

Size breakdown of the measured cx binary: 

```text
SIZE_BREAKDOWN format=elf total=2349065 text=0 rodata=0 data=0 bss=0 embedded_std=0 tables=0 debug=0 unaccounted=2349065 memory_only_bss=67108864 packed_unaccounted=0 mixed_load_unaccounted=2348945
```

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=60, partial=4, refused=8)
