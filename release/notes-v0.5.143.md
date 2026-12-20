# cx v0.5.143 Release Notes

- **Version**: `v0.5.143`
- **Pinned `cx-pkgs` commit**: `54d9f8638295b6124aab4de12ebd332e71e60876`
- Release tag: Pending
- Release assets (six targets): Pending
- Windows Authenticode signing: Pending
- Final SHA-256 checksums: Pending

## Behaviour Changes

- Rename user identifiers starting with `__cx_`. Both backends now reject this reserved prefix with `CXM-reserved-prefix`.
- Replace qualified `#pragma cx dock` directives with bare `#pragma cx dock`. Qualifiers now produce `CXM-pragma-dock-removed`.

## Fixed In

| Issue | Affected releases | Fixed in |
|---|---|---|
| On Windows x86_64, structured exceptions (SEH) raised through Tape callbacks could crash the process instead of reaching the host handler. Both backends now unwind these callbacks correctly. | v0.5.142 | v0.5.143 |
