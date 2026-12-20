# cx v0.5.143 Release Notes

- **Version**: `v0.5.143`
- **Pinned `cx-pkgs` commit**: `54d9f8638295b6124aab4de12ebd332e71e60876`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- Darwin `libSystem` imports now affect only the translation unit that declares them. An `fcntl` import in another file no longer changes how the default backend sets close-on-exec flags.

- The Tape backend now supports `strpbrk` from `<string.h>`.

- On glibc Linux x86_64, programs naming `dlopen` or `dlsym` use the System V ABI for calls through function pointers and callbacks on both backends. Run host library code on the main thread. Passing a variadic CX callback is rejected with `CXM-sysv-variadic-callback`. This support does not extend to musl or Linux arm64.

- Rename user identifiers starting with `__cx_`. Both backends now reject this reserved prefix with `CXM-reserved-prefix`.
- Replace qualified `#pragma cx dock` directives with bare `#pragma cx dock`. Qualifiers now produce `CXM-pragma-dock-removed`.

## Fixed In

| Issue | Affected releases | Fixed in |
|---|---|---|
| On Windows x86_64, structured exceptions (SEH) raised through Tape callbacks could crash the process instead of reaching the host handler. Both backends now unwind these callbacks correctly. | v0.5.142 | v0.5.143 |
