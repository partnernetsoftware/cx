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
| cx -run | 14.9 | 6.8 |
| python3 | 20.5 | 15.6 |
| node | 45.6 | 42.4 |
| bun | 1.3 | 0.9 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 17.3 |
| gcc -O0 | 53.5 |
| gcc -O2 | 94.4 |
| clang -O2 | 125.8 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 301.6 | 67.6 |
| bench/sieve.c | 1834.6 | 1241.1 |
| bench/hash.c | 1445.7 | 392.9 |
| bench/matmul.c | 696.8 | 101.6 |
| bench/qsort.c | 3713.5 | 891.0 |

## D12: cx Self-Compile and Binary Size

- cx binary size (bytes): 12244112 (`/home/devali/.local/bin/cx`)

| cx self-compile `-O2` median-of-3 (ms) | Last self-compiled binary (bytes) |
|---:|---:|
| 1115.5 | 2441370 |

Size breakdown of the measured cx binary: 

```text
SIZE_BREAKDOWN format=ape total=12244112 text=2413568 rodata=0 data=1536 bss=0 embedded_std=0 tables=0 debug=0 unaccounted=9829008 memory_only_bss=33554432 packed_unaccounted=9822329 mixed_load_unaccounted=0
```

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=61, partial=4, refused=7)

## External Corpus `#include` Audit (read-only)

```
INCLUDE_AUDIT dir=/home/devali/repos/bbt-zgrid status=NOT_PRESENT

## External Corpus `#include` Audit (read-only)

```
INCLUDE_AUDIT dir=/home/devali/repos/bbt-zgrid status=NOT_PRESENT
INCLUDE_AUDIT dir=/home/devali/repos/moltbaby scanned=0 hit_files=0 hit_lines=0
```
