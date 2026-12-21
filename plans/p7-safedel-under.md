# Design: `cx_rmtree_under(root, path)`, a rooted, handle-walking tree delete for all six targets

Status: approved by cc (2026-12-15), author 2:omp-cc2. Target version: v0.5.129. Section 5.1 revised
on cc's ruling of 2026-12-15 (kernel32 only, no ntdll). POSIX half (U1) implemented; Windows half (U2)
implemented in the `cx_shared_rmtree_win` fragment after the kernel32 probe passed natively (U2a,
5c505a86). U2b deviations from the text below are marked "U2b:".

Depends on the v0.5.128 `realpath` fix. Before that fix, cx's own `realpath` returned its input
unchanged and did not report a missing path, so the POSIX canonical-form check (section 3) cannot
be trusted on an older compiler. The implementation lands only on a tree that already has that
fix, and the tests include a non-canonical root case (section 6, N7).

Rulings this design follows (cc, 2026-12-15):

- A new builtin `cx_rmtree_under(root, path)`. It has no global state; the caller passes, byte for
  byte, the root it recorded when it created the tree. The builtin gets a row in
  `facts/builtin-abi.tsv`.
- The 2026-10-23 commissar ruling stands unchanged. The old `cx_rmtree(path)`, `cx_remove` and
  `cx_trash` keep refusing every call on Windows (fail closed). Only the new interface deletes on
  Windows, and only below an explicitly given root. No safety ruling is overturned, so no owner
  signature is needed.
- The walk opens each level through the handle of the level above it, never by re-resolving a path
  string. On Windows that is `NtCreateFile` relative to the parent handle. On POSIX it is `openat`
  with `O_NOFOLLOW`. The six targets have the same semantics.

## 1. Problem

**Where cx_rmtree stood.** Up to v0.5.128 the `cx_rmtree` that cx.com compiles into a .cx program
did not use the guard. It forked `/bin/rm -rf -- PATH`, on lnx/x86_64, lnx/arm64 and osx/x86_64.
osx/arm64 and win/arm64 rejected the call at compile time. win/x86_64 carried the `/bin/rm` string,
but its fork is a stub. Only the host drivers (gcc_cx and clang_cx through `include/cx.h`) went
through `unisa_safedel`.

**What v0.5.129 safety item (a) changed.**
- The builtin is now the guard itself, compiled into the program. It lives in
  `src/cx_native_x64_preludes.src` as the fragments `cx_shared_rmtree_posix`,
  `cx_shared_rmtree_dents_lnx`, `cx_shared_rmtree_dents_darwin` and `cx_shared_rmtree_win`.
- The rules are those of `include/unisa_safedel.h`, with purge and recursive set:
  - the same refusal list and whitelist, in the same order, with the same wording;
  - ceilings of 1000 entries and depth 128;
  - results 0, 1 or 3, plus one `cx_rmtree:` line on stderr.
- The `safedel-rules` gate keeps the two copies equal. It compares the string literals of both
  marked policy regions item by item, and the two ceilings. The `rmtree-guard` suite (57 cases)
  checks the behavior.
- On POSIX the walk goes by descriptor (section 5.2). On Windows every call is refused (3),
  unchanged.

**What is still missing.** Two gaps remain, and `cx_rmtree_under` closes both.
- **Windows.** A check cannot delete its own scratch tree through the guard there, because
  `cx_rmtree` refuses everything. cx-pkgs works around this in `testx.check` 0.2.10:
  - `tk_cleanup` falls back to std `sy_remove_all` for directories that `tk_scratch` made;
  - the comparison uses the temp root recorded when the directory was made.

  That workaround bypasses the guard. It is removed once the cx-pkgs floor compiler has
  `cx_rmtree_under` (section 9).
- **The environment at delete time.** `cx_rmtree` finds its roots in the environment of the moment
  it is called: `$TMPDIR`, `$HOME` and the cwd. A caller that changed `TMPDIR` after creating its
  tree is refused. `check-real-corpus` had to restore `TMPDIR` before its cleanup for this reason.
  A caller that recorded the root when it made the tree should pass that root instead.

**Final layering.**
- `cx_rmtree(path)` keeps the refusal list. It finds the allowed root that holds `path` and then
  calls `cx_rmtree_under(root, path)`.
- The handle walk then exists once per OS. `cx_rmtree` adds only the step that picks the root.

## 2. Interface

```c
int cx_rmtree_under(const char *root, const char *path);
```

- **`root`:** the canonical path (section 3) of an existing directory, as the caller recorded it
  when it created the tree. It must itself be an allowed place (section 4).
- **`path`:** the canonical path of the tree to delete. It must lie strictly below `root`:
  `root`, one separator, then one or more components.
- **Results:**
  - 0 when the tree is deleted. A missing `path` whose checks pass also returns 0, matching
    `cx_rmtree`.
  - 3 (`SAFEDEL_REFUSED`) when any check refuses; nothing is deleted.
  - 1 (`SAFEDEL_FAILED`) for an I/O error after every check passed (section 2.1).
- **Diagnostics:** one `cx_rmtree_under: <path>: <why>` line on stderr, like `_cx_del`.
- **Flags:** purge and recursive only. There is no trash variant and no dry run.
- **ABI row:** `result	cx_rmtree_under	i2` in `facts/builtin-abi.tsv`, plus the `icx_rmtree_under`
  entry in `src/cx_builtin_abi.cx`.
- **Placement:** the implementation lives in `include/unisa_safedel.h` (and its `nn/include`
  copy) as `unisa_safedel_under(root, path, why, whylen)`. Each body sits in its own
  `-ftrim-libc` guard, as now.
- **No `max_files` parameter:** the fixed ceilings apply, as for `cx_rmtree`.

### 2.1 Partial deletion

- The walk deletes as it goes and stops at the first I/O failure. A failure is a delete, open,
  enumeration or disposition error after every check passed.
- What was already deleted is not rolled back. Everything not yet reached stays as it was.
- Before returning 1, the builtin writes the path of the first failure and the operating system's
  error code to stderr: `cx_rmtree_under: <failed path>: <operation>: <errno or Win32 error> (<text>)`.
  Only the first failure is reported; the walk does not continue past it.
- Callers must not treat 1 as success. A caller that needs the tree gone either retries, or
  reports the failure with the stderr line. `testx` counts it as a `scratch-cleanup` failure.

## 3. Canonical form, compared byte for byte

Both arguments must already be in canonical form; the builtin never normalizes them. It checks
that each string equals the form the operating system reports for the opened object, byte for byte.

- **POSIX:**
  - canonical form = `realpath()` of the object;
  - absolute, `/` separators, no `.` or `..` component, no repeated or trailing `/`, no symlink
    component.
- **Windows:**
  - canonical form = `GetFinalPathNameByHandleW(h, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS)` of a
    handle opened on the object;
  - the leading `\\?\` is removed, the result is converted from UTF-16 to UTF-8, and `\` is the
    only separator;
  - so it has a drive-letter path in the file system's own case, long names (never 8.3), and no
    trailing dots or spaces.
- **Callers record this form.** cx-pkgs std gains `sy_final_path(path, out, cap)`, which returns
  exactly this string on every target (section 9). Callers record its result at creation time.
- **Lexical refusals before any open:**
  - an empty string;
  - a relative path;
  - any `.` or `..` component, with either separator;
  - `/` in a Windows path;
  - a repeated separator;
  - a trailing separator;
  - on Windows:
    - a `:` other than the drive letter's (alternate data streams);
    - a component ending in `.` or a space;
    - a prefix of `\\`, `//`, `\\?\`, `\\.\` or `\??\` (UNC and device paths).
- **Checks after open:**
  - the canonical form of the opened root must equal `root` byte for byte;
  - the canonical form of the opened target must equal `path` byte for byte.

  Any alias fails these checks: an 8.3 short name, a different case, a junction or symlink in an
  ancestor, a subst drive, a mapped drive. The guard never case-folds, never expands short names,
  and never resolves an alias on the caller's behalf.

## 4. Allowed roots

`root` must pass the existing whitelist and refusal list, applied to its canonical form.

- **Allowed:**
  - strictly below a temp root;
  - strictly below a repository's `out/` or `.trash/`;
  - strictly below a listed `$HOME/.cache/unisacc` cache subdirectory.
- **Refused:** home, the cwd, a repository root, any of their ancestors, and anything inside
  `.git`.
- **Temp roots on Windows:** `GetTempPathW` and `%TEMP%`, each in canonical form (section 3). On
  GitHub runners `%TEMP%` is `C:\Users\RUNNER~1\AppData\Local\Temp`, an 8.3 form; its canonical
  form is the long form, and that is what roots are compared with.
  - U2b: `%TMP%` and `%TEMP%`, without a `GetTempPathW` import. `GetTempPathW` reads `TMP`, then
    `TEMP`, then falls back to the user profile or the Windows directory; the guard takes only the
    two variables, so the fallbacks are never temp roots (fail closed).
  - U2b: a repository is an ancestor of the root that holds `.git` (`GetFileAttributesA`); the
    root must then lie in its `out` or `.trash`. The cwd, `%USERPROFILE%` and their ancestors are
    refused. The `$HOME/.cache/unisacc` cache chains are not allowed roots on Windows.
- **Unchanged rules:** the entry ceiling (`SAFEDEL_MAX_FILES` or the listed cache ceiling), the
  depth limit (`SAFEDEL_DEPTH`), the refusal of a `.git` entry anywhere in the tree, and the
  refusal of other file systems all apply as today.
- **Other file systems on Windows:** a different volume serial number from the root's.

## 5. The walk, by handle

All levels are opened relative to the handle of the level above. Each opened object is checked
before it is used, and it is deleted through that same handle. A path string is resolved once, for
the root only.

### 5.1 Windows (kernel32 only)

The builtin is a runtime fragment compiled into the program. Such a fragment reaches Windows only
through PE imports, and `src/cx_pe64.cx` imports `kernel32.dll` and the `api-ms-win-crt-*` groups
only (`tools/pe-shape.cx` enforces that set). The std host-call path (`_ux_load`/`_ux_call`, which
`sy_privdir_*` uses for `NtCreateFile`) belongs to cx-pkgs std and is not available to a builtin. So
the walk uses kernel32 calls only; no ntdll import, and the PE import policy does not change.

1. **Open the root.** `CreateFileW(root, FILE_LIST_DIRECTORY | SYNCHRONIZE | FILE_READ_ATTRIBUTES |
   DELETE, share all, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT)`.
   Refuse when:
   - the object is a reparse point (`FILE_ATTRIBUTE_REPARSE_POINT`), or not a directory;
   - its canonical form (`GetFinalPathNameByHandleW`, section 3) differs from `root`;
   - **the volume cannot open by file id:** `GetVolumeInformationByHandleW` flags lack
     `FILE_SUPPORTS_OPEN_BY_FILE_ID`. That is the precondition of every later open.

   Record the volume serial and the 128-bit file id with
   `GetFileInformationByHandleEx(FileIdInfo)`.
2. **Enumerate by handle.** `GetFileInformationByHandleEx(dir, FileIdExtdDirectoryInfo)` (restart
   class first), which gives each child's name, attributes, reparse tag and **128-bit
   `FILE_ID_128`**.
3. **Identify a child by its id.** `OpenFileById(dir, &desc, access, share all, 0,
   FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT)`:
   - `desc.Type = ExtendedFileIdType` with the full 128-bit `FILE_ID_128` from the listing, never
     truncated to 64 bits;
   - after the open, `GetFileInformationByHandleEx(FileIdInfo)` must give the root's volume serial
     and exactly the listed id;
   - **the parent must be the current directory handle.** A hard link can give one id to names in
     several directories, so the opened object must be reachable as `<current directory>\<name>`:
     its canonical form must equal the current directory's canonical form plus `\` plus the listed
     name.

   Any mismatch means the entry was swapped after it was listed. The guard refuses it (3) and does
   not touch the object it opened.

   **A handle opened by id cannot delete.** It names no link, and NTFS refuses a delete
   disposition through it with `ERROR_INVALID_PARAMETER` (87). That is the native result in
   cx-behav-gate run 49456639726 on cee15fcd (`windows-latest` and `windows-11-arm`), and
   `tests/win-kernel32-probe.c` pins it. So every object that step 5 deletes is opened a second
   time **by name**:
   - the path is `\\?\` + the current directory's canonical form + `\` + the listed name;
   - the open uses `CreateFileW(..., DELETE | FILE_READ_ATTRIBUTES, share all, OPEN_EXISTING,
     FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT)`, so a final reparse point is
     opened as itself;
   - before the delete, `GetFileInformationByHandleEx(FileIdInfo)` on that handle must give the
     root's volume serial and exactly the listed 128-bit id. The id check binds the name-opened
     handle to the listed object, so a swap between listing and open is refused (3), and the
     delete goes through the handle that was checked;
   - **the name that handle opened must be the expected one** (cc). The open re-parses the whole
     path, and `FILE_FLAG_OPEN_REPARSE_POINT` covers only the last component. If an ancestor
     became a junction after the listing, the open can reach another link name of the same file
     (for example a hard link outside the root): the id still matches, but the disposition removes
     the name the handle opened. So `GetFinalPathNameByHandleW(handle, FILE_NAME_NORMALIZED |
     VOLUME_NAME_DOS)` must equal the root's canonical form plus the relative path byte for byte;
     otherwise the guard refuses (3) and deletes nothing. `tests/win-kernel32-probe.c` checks the
     comparison on a plain file; the negative controls (an ancestor swapped for a junction, a hard
     link outside the root) are U2b cases.
4. **Descend to the target.** From the root, each component of `path` is found in the listing of
   the level above and opened as in step 3:
   - an intermediate reparse point is refused;
   - an object on another volume is refused;
   - the target itself must not be a reparse point (refused, never followed, never deleted), and
     its canonical form must equal `path`.
5. **Delete the target directory's contents, depth first.**
   - **Reparse point child:** opened by name with `FILE_FLAG_OPEN_REPARSE_POINT` and `DELETE`,
     checked against its listed id and deleted through that handle. This removes the link itself;
     its target is never entered.
   - **File child:** opened by name, checked against its listed id, deleted through that handle.
   - **Directory child:** checked as in step 3, recursed into, then opened by name, checked
     against its listed id and deleted through that handle.

   The count pass (ceiling, depth, `.git`, volume) runs first, as on POSIX.
6. **Delete through the handle.** Use `SetFileInformationByHandle(FileDispositionInfoEx,
   FILE_DISPOSITION_FLAG_DELETE | FILE_DISPOSITION_FLAG_POSIX_SEMANTICS |
   FILE_DISPOSITION_FLAG_IGNORE_READONLY_ATTRIBUTE)`. With POSIX semantics, the name disappears
   when the handle closes, even while another process holds the file open with delete sharing.
   - Where `FileDispositionInfoEx` is unsupported (before Windows 10 1607), use `FileDispositionInfo`.
   - A file that is open without delete sharing fails with `SAFEDEL_FAILED`, naming it.
7. **API access: kernel32 imports only.** Both backends gain these imports in their Windows name
   tables (`w_cnames`/`w_dnames`/`w_is_k32` on x86_64, `g_a64_w_*` on arm64):
   - `CreateFileW` (7 arguments) and `GetVolumeInformationByHandleW` (8) with all their arguments; x86_64
     needs a thunk that forwards 7 or more arguments;
   - `GetFileInformationByHandleEx`, `OpenFileById` (identity checks only, never deletion),
     `SetFileInformationByHandle`;
   - `CloseHandle`, `GetLastError` and `GetFinalPathNameByHandleW`, already imported.

   Rules for the change:
   - The new imports are added to `facts/pe-shape-baseline.tsv`, with a size and slot attribution.
   - Each backend gets a minimal probe that calls only these APIs. The probes must pass in the
     native `windows-latest` and `windows-11-arm` jobs (cx-behav-gate) before the guard uses
     the APIs.
   - There is no `#include` of Windows headers. Paths are UTF-8 at the interface and UTF-16 inside.
   - Records are raw byte offsets, as in the existing Windows fragments.

### 5.2 POSIX (Linux and macOS)

**Landed in v0.5.129 (a), in `cx_rmtree`.** (Steps 1-2 were replaced in U1, see the end of step 7.) The
target is resolved once: realpath of the parent
plus the last name. The walk then runs as follows:

1. **Parent.** `open(parent, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC)`, then
   `fstatat(pfd, name, AT_SYMLINK_NOFOLLOW)`.
   - Another `st_dev` than the parent's means a mount point, which is refused.
   - A symlink, or anything that is not a directory, is removed with `unlinkat(pfd, name, 0)`.
2. **Target directory.** `openat(pfd, name, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC)`,
   then `fstat`. `st_dev` and `st_ino` must equal the `fstatat` result; otherwise the call is
   refused.
3. **Count pass, before anything is deleted.**
   - Entries are read with `getdents64` on Linux (record length at byte 16, name at byte 19). On
     Darwin they are read with `getdirentries64` (name at byte 21). Each read fills a 2 KiB stack
     buffer.
   - Each entry gets `fstatat(dirfd, name, AT_SYMLINK_NOFOLLOW)`.
   - Refused: an entry named `.git`, another device, a depth of 128 or more, and more than 1000
     entries counting the target.
   - Subdirectories are opened with `openat` and `O_NOFOLLOW`, and their dev/ino are checked again.
4. **Purge pass.** Each directory is read in batches, starting again at offset 0 (`lseek`) for
   each batch.
   - Every entry in a batch is removed through the directory descriptor. A file or link goes with
     `unlinkat(dirfd, name, 0)`.
   - A directory is opened with `openat` and `O_NOFOLLOW` and checked against its dev/ino. The
     walk recurses into it, then removes it with `unlinkat(dirfd, name, AT_REMOVEDIR)`.
   - The pass ends when a batch holds only `.` and `..`. The first failure stops the walk with
     result 1.
5. **No allocation.** The walk uses no `fdopendir` and no `malloc`. The native runtime pulls in
   only the libc pieces that the user source names, so the fragment carries its own realpath
   (lstat and readlink, at most 40 links) and its own string helpers.
6. **Darwin.** The calls are the same. Since v0.5.129, `fstatat` is `fstatat64` (syscall 470).
   Syscall 469 fills the legacy `struct stat`, while cx's Darwin record is the stat64 layout.
   `getcwd` is `fcntl(F_GETPATH)` on `.`. `O_NOFOLLOW_ANY` is not used yet.
7. **Residual races.**
   - (a) opened the parent by its resolved path string, so an ancestor swapped between the realpath
     check and that open went undetected. U1 closed this for `cx_rmtree` too: it now finds the
     whitelisted root that holds the target (`<repo>/out`, `<repo>/.trash`, the chains root or the
     deeper temp root) and runs the walk of `cx_rmtree_under` from that root, a symbolic link as
     the last component being removed as the link because `cx_rmtree` has already checked where
     it points.
   - Inside the tree the residual is the one in step 4 of the list below.

**`cx_rmtree_under` (implemented in U1 for Linux and macOS, `__cx_rmt_walk` in the builtin and
`unisa_safedel_under` in the header), the same structure, with these calls:**

1. **Open the root.** `open(root, O_RDONLY | O_DIRECTORY | O_NOFOLLOW | O_CLOEXEC)`; `realpath(root)`
   must equal `root`. Record `st_dev` and `st_ino` with `fstat`.
2. **Descend to the target.** `openat(parent, component, O_RDONLY | O_DIRECTORY | O_NOFOLLOW |
   O_CLOEXEC)` per intermediate component. The last component is checked with
   `fstatat(AT_SYMLINK_NOFOLLOW)`:
   - a symlink is refused;
   - a directory is opened the same way; as every level came from the canonical root by
     `O_NOFOLLOW`, the path walked is `path` itself, with no realpath call;
   - a component that is missing, or a non-directory on the way, means nothing to delete (0);
     a symbolic link on the way is refused (Linux reports `ENOTDIR` for `O_DIRECTORY | O_NOFOLLOW`
     on a link, so the entry is examined with `fstatat`);
   - a plain file under the root is unlinked with `unlinkat(parent, name, 0)`.
3. **Enumerate and delete.** Reuse the count and purge passes of (a), steps 3 and 4 above: the
   count pass runs first, then the purge reads entries in batches from offset 0. There is no
   `fdopendir`.
   - For each entry, call `fstatat(dirfd, name, AT_SYMLINK_NOFOLLOW)`.
   - **Symlink:** `unlinkat(dirfd, name, 0)`; the target is never entered.
   - **Directory:**
     - `openat(dirfd, name, O_DIRECTORY | O_NOFOLLOW)`, then `fstat` the descriptor;
     - `st_dev` and `st_ino` must equal the `fstatat` result; a different `st_dev` from the root's
       is a mount point and is refused;
     - recurse, then `unlinkat(dirfd, name, AT_REMOVEDIR)`.
   - **Other entry:** `unlinkat(dirfd, name, 0)`.
4. **Remaining race.** POSIX cannot unlink by descriptor. Between the `fstatat` and the
   `unlinkat` of a non-directory, a racer can swap the name. The swap stays inside the same
   directory, which the guard already owns, and unlinking a name never follows it, so nothing
   outside the tree can be reached. The design records this as the accepted residual. Linux
   `AT_EMPTY_PATH` cannot unlink.
5. **macOS.** The same calls exist: `openat`, `fstatat` (as `fstatat64`, syscall 470), `unlinkat`,
   `getdirentries64` and `O_NOFOLLOW`. `O_NOFOLLOW_ANY` (macOS 11+) is used for the root open when
   available.

### 5.3 Six-target semantics

| | lnx x64/arm64 | osx x64/arm64 | win x64/arm64 |
| --- | --- | --- | --- |
| root check | realpath equals root | realpath equals root | final path equals root |
| link inside the tree | `unlinkat` the link | `unlinkat` the link | delete the reparse point by handle |
| link as the target, or in an ancestor | refused | refused | refused |
| swap detected | dev/ino mismatch: refused | dev/ino mismatch: refused | file id mismatch: refused |
| another file system | refused | refused | refused |
| result codes and stderr line | same | same | same |

## 6. Negative controls (all must return 3, delete nothing, and leave the outside intact)

Each class has a native Windows case. Where the concept exists on POSIX, the same case runs there
too. Every case first creates an "outside" directory holding a file, and afterwards checks that
the file's content is unchanged.

| # | Class | Windows cases | POSIX cases |
| --- | --- | --- | --- |
| N1 | path outside the root | a sibling of the root; the root itself; the root's parent; another drive (`D:\` when present, else skipped with the drive list as evidence) | sibling, root, parent |
| N2 | junction pointing outside the root | (a) an ancestor component of `path` is a junction to the outside; (b) `root` itself is a junction; (c) `path` itself is a junction; (d) a junction is swapped in for a listed directory during the walk (section 7) | the same with symlinks |
| N3 | `..` and `.` | `root\a\..\..\x`, `root\.\x`, `root\a\..`, both with `\` and `/` | `root/a/../../x`, `root/./x` |
| N4 | UNC and device paths | `\\localhost\C$\...\root\x`, `\\?\C:\...\x`, `\\.\C:\...\x`, `//?/C:/...`, as `path` and as `root` | `//host/x` as root, refused lexically |
| N5 | 8.3 short name | `path` or `root` with a component in its `GetShortPathNameW` form (`RUNNER~1` on runners, plus a long-named directory made for the test) | n/a |
| N6 | other aliases | lower-case drive or component; trailing `.` or space; `:stream`; `/` separators; a subst drive (when `subst` works on the runner) | a trailing `/`; a repeated `/` |
| N7 | non-canonical root | `root` with a component reached through a junction (its final path differs) | `root` with a symbolic-link component; `root` given as a relative path. Both rely on the v0.5.128 `realpath` fix |
| N8 | root volume without stable file ids | `root` on a volume whose `FILE_SUPPORTS_OPEN_BY_FILE_ID` flag is clear (a FAT32 or exFAT VHD when the runner can mount one; else a known skip with the mount attempt as evidence) | n/a |

- **Volumes without 8.3 names.** When 8.3 generation is off on the test volume (the short form
  equals the long form), N5 does not pass silently. It is a known skip in the skip table with the
  `fsutil 8dot3name query` output as evidence (rules: "untested is never PASS").

**Partial-deletion control:** a tree with a file held open without delete sharing (Windows), or a
directory without write permission partway down (POSIX, non-root).

- Expected: 1.
- The entries visited before the failure are gone; the rest are unchanged.
- stderr names the first failing path and its error code.

**Positive controls, which must return 0:**

- a tree with files, empty and nested directories, and a read-only file;
- a tree holding a junction or symlink to an outside directory: the link is removed and the
  outside is intact (the same case as cx-pkgs `check-remove-all-links` and `check-testx-cleanup`);
- a missing `path`;
- a tree at exactly the entry ceiling, and one entry over it, which is refused.

## 7. TOCTOU tests

Races are made deterministic with an injection hook, following the existing
`UNISACC_PROC_INJECT_*` pattern in std.

- **Hook:** when `UNISACC_SAFEDEL_INJECT_SWAP=<name>` is set, the walk calls a test hook after it
  lists a directory and before it opens the child `<name>`. The test's hook replaces that child
  with a junction (Windows) or symlink (POSIX) pointing outside.
- **Expected result:** refused (3), the outside file intact, and the swapped-in link still in
  place.
- **Variants:**
  - a swap of an intermediate component between root open and descent;
  - a swap of the top target.
- **Release builds:** the hook is compiled in only with `-DUNISACC_SAFEDEL_TEST`, so the default
  prelude has no environment lookup.
- U2b: the builtin fragment cannot see `-D` flags, so the Windows walk has a null function pointer
  `cx_rmtree_under_test_hook(dir, name)` instead. It is called after a listing and before each
  child is opened (by id or by name). Only the program itself can set it; there is no environment
  lookup. `tests/win-rmtree-under.c` uses it for two swaps: an ancestor replaced by a junction to
  a directory holding another link name of the same file (the id matches, the final path does not),
  and a directory below the target replaced by a junction during the count pass.

## 8. Tests and gates in cx

- U2b: the Windows cases live in `tests/win-rmtree-under.c`, which `tools/ci-behav-win.cx` builds
  with the fresh native compiler, once per backend (default and `--via-tape`), and runs on
  `windows-latest` and `windows-11-arm` (`WIN_RMTREE_UNDER PASS cases=N short83=tested|untested`).
  It includes a root that is the current directory, or an ancestor of it: 3, nothing deleted.
  `tests/rmtree-under-nocwd.c` runs on every target and both backends: a cwd that cannot be determined is
  refused with 3, `errno` is the one of the failure, and nothing is deleted. On Windows that includes a cwd
  whose final path is a UNC path. A drive root is an ordinary cwd. A cwd whose final path cannot be read or
  has no drive letter (a directory mapped into a Hyper-V container) is compared by object instead of by text: it
  is accepted only when it is on another volume than the root (`GetFileInformationByHandle`) and no directory
  its path passes through is the root. `%TMP%` and `%TEMP%` have no such fallback.
  `tests/check-rmtree-guard.cx` checks statically that the Windows builds of both backends carry the
  handle walk instead of the refusal.
- U2c (cc's follow-ups after U2b):
  - **Test hook.** `cx_rmtree_under_test_hook` is for tests only. `tests/check-rmtree-guard.cx`
    walks cx and `$CX_PKGS` and refuses any assignment to it outside a `tests` directory, with a
    fixture that must be found and one under `tests` that must not.
  - **Native mutant.** `tools/ci-behav-win.cx` builds a compiler whose Windows fragment skips the
    final-path check of a name-opened handle (the fragment is restored, regenerated and checked
    before anything else runs) and requires the suite built with it to fail
    `swap-ancestor-hardlink` (`WIN_RMTREE_UNDER_MUTANT KILLED`): the Linux mutation gate cannot
    run Windows.
  - **Limits.** `facts/rmtree-under-caps.tsv` lists every limit for both sides: path bytes (4096),
    path bytes below the root (4096), entries (1000), depth (128: 127 nested levels are allowed on
    both sides; Windows allowed 128 before U2c) and Windows name bytes (1020; NTFS names reach 510).
    Each Windows refusal carries its value and is in both Windows builds, each POSIX refusal in the
    POSIX builds, and each row names its case; `tools/check-tool-caps.cx` is for tool input
    capacities and does not apply to these run-time limits (cc).
- **Placement:** a new suite `tests/check-safedel-under.cx` with the cases of sections 6 and 7,
  generated as families. The class is crossed with the target kind (file, empty directory, tree,
  link) and with where the problem sits (root, ancestor, target, child), from a fact table
  `tests/safedel-under-cases.tsv` (rule T2).
- **Red first (T1):** on the current compiler the builtin does not exist, so the red run is a
  link failure. For the logic, the red run is a mutant of the guard that skips the canonical check
  or follows reparse points; each negative class must kill at least one mutant (T5).
- **Native CI:** all six native CI cells run the suite. win/arm64 needs a native compiler
  build, because x64 emulation is not ARM evidence. The old `cx_rmtree` Windows refusal gets a
  regression case: it must still return 3 on Windows.
- **Gates:** `tools/check-tool-caps.cx` covers the new fixed caps (path length, depth, entries).

## 9. Rollout and cx-pkgs follow-up

1. v0.5.129 implements and releases `cx_rmtree_under` (cx repo; implementer and integrator to be
   assigned by agy-pm).
2. **cx-pkgs std:** add `sy_final_path(path, out, cap)`, which produces the canonical form of
   section 3. Two limits of the current code motivate it:
   - Windows `realpath` in the prelude cannot open directories, so it falls back to
     `GetFullPathNameA`, which does not expand 8.3 names;
   - std's own `sy_lstat` already opens directories with `BACKUP_SEMANTICS`.

   It gets its own std test on the six targets.
3. **cx-pkgs testx:** once the floor compiler is at least the release that has the builtin:
   - `tk_scratch` records `sy_final_path(dir)` at creation;
   - `tk_cleanup` calls `cx_rmtree_under(recorded root, dir)` on every target;
   - the `sy_remove_all` fallback is removed (the testx README to-do).

   `check-remove-all-links` and `check-testx-cleanup` remain the regressions. Until then the
   fallback stays, because the floor cell would otherwise regress.

## 10. Decisions from review

- **Files other processes hold open: both results are accepted and documented.**
  - With the POSIX-semantics delete, an open file leaves the name space at once and its data lives
    until the last handle closes; the builtin returns 0.
  - With the legacy `FileDispositionInfo` fallback, or with a handle opened without delete
    sharing, the delete fails; the builtin returns 1 (section 2.1).
- **Volumes without stable file ids are refused as roots.** A root on a volume whose
  `FILE_SUPPORTS_OPEN_BY_FILE_ID` flag is clear (`GetVolumeInformationByHandleW`), such as FAT32
  or exFAT, is refused (3). Temp and repository directories on runners are NTFS or ReFS.
- **Long paths.** Below the root the guard opens by id or by a `\\?\` full path built from the
  canonical form of the directory handle, so `MAX_PATH` does not apply.
  The root is opened with a `\\?\` prefix the guard adds internally. A caller that passes that
  prefix is still refused (N4).
- **No `max_files` parameter.** The fixed ceilings apply, as for `cx_rmtree`.
- **Dependency on v0.5.128 `realpath`.** See the status note at the top; N7 is the test.
- **Partial deletion.** As in section 2.1: no rollback, the first failure on stderr, and 1 is
  never success.
