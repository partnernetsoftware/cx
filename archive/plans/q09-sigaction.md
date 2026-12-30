# `<signal.h>` on both backends (q09)

- `src/cx_main.cx` holds the header: types and constants per system, and C functions that stay in a program
  only when it names one. Both backends compile the same text.
- Linux, default backend: `sigaction` calls `rt_sigaction` with the user's handler. x86_64 needs a restorer,
  a 7-byte function the backend adds when it is referenced; arm64 returns through the vDSO.
- macOS, default backend: `struct sigaction` is libSystem's 16-byte record and `sigaction` is imported, so
  libSystem supplies the trampoline.
- `--via-tape`: the kernel enters a C stub, and a trampoline passes the signal number, or with `SA_SIGINFO`
  also `siginfo_t *` and the context.
- Windows does not deliver signals to a handler. Both backends refuse with `CXM-signal-no-native`.
- Without the header the default backend refuses `sigaction` and `signal` with `CXM-signal-header`
  (arm64 still has its built-in `signal`).

Change to the frozen backends: the restorer, one more built-in record slot for the anonymous union, and a
statement such as `sigaction(...)` or `stat(...)`, which x86_64 took for a declaration of the record.

Gate: `real-signal-legacy` compares `tests/signal/matrix.c` with the host cc.
