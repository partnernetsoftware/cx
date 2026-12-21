# Windows invalid-parameter startup policy

The Windows standalone CRT in the four PE entry emitters does not run the MSVC CRT startup. With no invalid-parameter handler, UCRT turns bad low-level file descriptors into `FAST_FAIL_INVALID_ARG` (`0xC0000409`) instead of returning `-1` with `errno=EBADF`. The other supported OSes return the error to the caller.

Install `_set_invalid_parameter_handler` before standard-descriptor initialization and application entry for default and Tape PE images on x86_64 and arm64. The callback is an ABI-correct leaf which returns; UCRT retains responsibility for deciding which calls return an error and which error to set. This is a process-wide UCRT policy, not a translation limited to file descriptors. It does not suppress explicit aborts, SEH faults, or Windows fail-fast paths that do not consult the handler. There is no POSIX startup change.

The x64 in-process PE loader must restore the original UCRT handler before unmapping a guest on either normal return or the exception path, since the guest startup callback resides in its executable image. Disk-mode programs own their handler for the lifetime of the process.

Acceptance: run one process per case for an out-of-range `close`, a second `close` of a successfully opened and closed file, and bad-descriptor `read`, `write`, and `lseek`. Reset `errno` immediately before each call. Each case must return `-1/EBADF` and execute the success write; compare native Windows x86_64 and arm64 using both backends. Record red on the exact parent and green on the candidate. Existing PE import and startup checks stay green.
