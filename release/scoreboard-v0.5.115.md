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

## D4: Script Startup (`-run` cold / warm, median-of-5; native ELF vs APE shell split)

| Tool | Cold (ms) | Warm median (ms) |
|---|---:|---:|
| D4a cx -run (native ELF, median-of-5) | 11.0 | 8.7 |
| D4b cx.com -run (APE shell, median-of-5) | UNMEASURED (set CX_APE_BIN) | UNMEASURED |
| python3 | 19.5 | 16.1 |
| node | 38.9 | 36.5 |
| bun | 1.0 | 0.7 |

## D5: Compile Speed (`bench/fib.c`, median-of-3)

| Compiler | Compile median-of-3 (ms) |
|---|---:|
| cx | 21.6 |
| gcc -O0 | 52.0 |
| gcc -O2 | 99.1 |
| clang -O2 | 125.1 |
| tcc | MISSING |

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|

## D6: Benchmark Runtime (median-of-3)

| Benchmark | cx median-of-3 (ms) | gcc -O2 median-of-3 (ms) |
|---|---:|---:|
| bench/fib.c | 180.4 | 39.1 |
| bench/sieve.c | 1700.0 | 1130.9 |
| bench/hash.c | 1377.2 | 392.9 |
| bench/matmul.c | 537.9 | 103.3 |
| bench/qsort.c | 3400.8 | 872.8 |

## D12: cx Self-Compile and Binary Size

- src/ total bytes: 1855864
- cx binary size (bytes): 4359616 (`/home/devali/.local/bin/cx`)

| cx self-compile `-O2` median-of-3 (ms) | Last self-compiled binary (bytes) |
|---:|---:|
| 1412.9 | 2434821 |

Size breakdown of the measured cx binary: 

```text
SIZE_BREAKDOWN format=ape total=4359616 text=2416640 rodata=0 data=1536 bss=0 embedded_std=0 tables=0 debug=0 unaccounted=1941440 memory_only_bss=33554432 packed_unaccounted=1938845 mixed_load_unaccounted=0
```

## C99 Coverage (`facts/c99-features.tsv`)

- Total subclauses: 72 (supported=61, partial=4, refused=7)
