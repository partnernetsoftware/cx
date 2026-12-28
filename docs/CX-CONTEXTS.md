# `__builtin_cx_contexts` Calling Convention and ABI

> Notice: `struct __cx_ctx_entry` and `struct __cx_ctx_table` are part of the
> runtime ABI shared with external runtimes (including `#9 cx-win32` and
> `sys.foreignrun`). Any change to field layout, alignment, or registration
> semantics MUST be coordinated with `#9 cx-win32` before landing.

## 1. Purpose

Tape-compiled static programs maintain per-thread stack bounds and arena state
in a runtime context table (`FE_CTX_TABLE`). When a program creates threads or
stacks outside the compiler's default main-thread setup (for example, host
`pthread_create`, `#9 cx-win32`, or a static program using `mmap`-allocated
stacks), it registers a lookup table via `__builtin_cx_contexts` so the Tape
runtime can locate the calling thread's context entry from its current stack
pointer.

## 2. Feature Macro and Prototype

The compiler predefines `__CX_CONTEXT_TABLE__` (value `1`) on targets that
support the Tape context table (`lnx/x86_64`, `lnx/arm64` in freestanding/static
Tape mode). Guard calls with `#if defined(__CX_CONTEXT_TABLE__)`.

```c
void *__builtin_cx_contexts(void *table);
```

- When `table != 0`: atomically installs `table` as the active context table
  (storing `table->epoch`, `table->hint` with release semantics, and `table`
  itself with release semantics) and returns a pointer to the main thread's
  `struct __cx_ctx_entry` (`&__cx_ctx_root`).
- When `table == 0`: leaves the registered table unchanged and returns
  `&__cx_ctx_root`.
- When compiled without `FE_CTX_TABLE` support: evaluates to `0` (`NULL`).

## 3. Data Structures (`src/cx_tape_runtime.src`)

All targets use LP64 (`unsigned` = 4 bytes, `int` = 4 bytes, `unsigned long` /
pointers = 8 bytes). User code MUST NOT use the reserved `__cx_` identifier
prefix when declaring matching structs (the compiler rejects `CXM-reserved-prefix`);
define local structs with any non-reserved tag (e.g. `struct ctx_entry` and
`struct ctx_table`) matching the exact layout below:

```c
struct __cx_ctx_entry {
    unsigned seq;
    unsigned epoch;
    int tid;
    /* 4 bytes padding */
    unsigned long lo;    /* inclusive lower bound of thread stack */
    unsigned long hi;    /* exclusive upper bound of thread stack (publish with release) */
    unsigned long alo;   /* inclusive lower bound of altstack, or 0 */
    unsigned long ahi;   /* exclusive upper bound of altstack, or 0 */
    unsigned long ctx;   /* pointer to 8-word (64-byte) per-thread Tape context array */
    unsigned long self;  /* optional runtime-owned self pointer */
    unsigned long block; /* optional runtime-owned arena block pointer */
    unsigned long guard; /* stack guard threshold (e.g. lo + 16384) */
};

struct __cx_ctx_table {
    struct __cx_ctx_entry *(*find)(unsigned long at);
    long (*altstack)(void *lo, void *hi);
    unsigned long *hint;  /* optional; may be NULL */
    unsigned long *epoch; /* optional; may be NULL */
};
```

## 4. Calling Rules

1. **Enable `FE_CTX_TABLE` in static executables**:
   - The compiler selects `FE_CTX_TABLE` on Linux static Tape builds when the
     program does NOT call `__builtin_cx_thread_start` (which selects
     `FE_CTX_THREAD`) and references a foreign-thread entry name recognized by
     the compiler (such as `sy_foreign_enter`, `pthread_create`, or
     `CreateThread`). Without `FE_CTX_TABLE`, `__builtin_cx_contexts` returns
     `0`.
2. **Register before switching onto external/custom stacks**: call
   `__builtin_cx_contexts(&table)` on the main thread (or in an
   `__attribute__((constructor))`) before any registered thread or custom stack
   executes Tape-instrumented functions.
3. **Mark callbacks and thread trampolines `__attribute__((no_split_stack))`**:
   - `table.find` and `table.altstack` are invoked from the runtime prologue
     when looking up the current stack; they MUST be marked
     `__attribute__((no_split_stack))` and MUST NOT trigger stack checks or
     large-frame arena allocation.
   - The thread/signal entry trampoline that populates `entry->lo`,
     `entry->guard`, `entry->ctx`, and publishes `entry->hi` MUST also be
     marked `__attribute__((no_split_stack))` so it runs before `find(sp)` can
     match.
4. **Publish `hi` with release semantics**: fill `lo`, `guard`, and `ctx`
   (pointing to zero-initialized `unsigned long ctx[8]`) first, then publish
   `hi` with `__atomic_store_n(&entry->hi, hi_val, __ATOMIC_RELEASE)`. In
   `find(at)`, load `hi` with `__ATOMIC_ACQUIRE` and match `at >= lo && at < hi`.
5. **Lifetime**: `table`, every context entry, and its `ctx[8]` backing array
   must remain valid for the entire lifetime of the thread or stack.

## 5. Reference Tests

- Static `mmap` stack registration: `tests/c1a-linux-contexts-static.c`
- Host `pthread_create` registration: `tests/c1a-linux-heap.c` (`-DHOST_THREADS`)
