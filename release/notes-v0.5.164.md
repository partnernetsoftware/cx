# cx v0.5.164 Release Notes

- **Version**: `v0.5.164`
- **Pinned `cx-pkgs` commit**: `f43b042224c74e708c61d62167b16f1a53722725` (`std.lock.tsv`), the same as in `v0.5.163`
- Release tag: `v0.5.164` -> `641965260386f891f8d69286d8f811ae1d8f548f`
- Release assets (six targets): `cx.com` (7368544 bytes), `SHA256SUMS.txt`, `cx.com.prov.tsv`
- Windows Authenticode signing: Valid, O=PARTNERNET SOFTWARE PTY LTD; Microsoft RFC3161 2026-12-31T19:56:26.5560000Z; run 53028957936, attempt 1
- Final SHA-256 checksums: `cx.com` `be1af6be762ff4264c98664bf37cd33092c9ecb4afbfca9a3618b133314544e4`; `SHA256SUMS.txt` `95fff59531cb2529e4db5024706888b062562658e4cbbbb758e2735e8a638ea8`; `cx.com.prov.tsv` `34667d1cbd9cd18d955b8b9794014d41367d4143e0218be5e90127bb472a3c43`

`v0.5.164` makes the boundary of a module hold from every side. A function that a module keeps to itself is out of reach for `.c` files, too, and is never exchanged for one of the same name in another file. C modules can share a structure from a header.

## Who needs to recompile

- **A program with two functions of the same name, of which at least one is `inline` without `static`, or `weak`, and at least one belongs to a module that does not export it** (`KI-163-02`). Older versions could call the wrong one without a message. Compile it again with this version.
- **A program that relies on `cx check` or `#pragma cx safe`, with a `//` comment that ends with a backslash** (`KI-163-01`). Older versions could miss a fault in the lines behind it. Run the check again.

## What may stop building

- **A `.c` file that declares by hand a function that a `.cx` module does not export**: refused with `CXM-private-function`. Before, only `.cx` files and C modules were refused. It holds for every module on the command line, also for one that no file uses.

  ```c
  /* c.c, built with a module m.cx that does not export secret */
  int secret(int);
  int main(void) { return secret(4); }
  /* cx: c.c: CXM-private-function: secret is private to m; a declaration does not reach it, the module has to export it */
  ```

  How to update: write `#pragma cx export secret` in the module. The declaration in the `.c` file can then stay. A module without an export list is not affected.
- **A private function marked `weak` that another file was meant to replace**: the module now calls its own function (`KI-163-02`). The program still builds, but does something else. How to update: export the function; an exported `weak` function gives way to a function of a `.c` file as before.

## Added

### C modules share a structure of a header
- Two C modules that include the same header can both export its `struct` or `union`, and pass, return and copy it by value (`KI-159-05`). If only one exports it, a pointer to it can go to the other. The export names the kind: `#pragma cx export struct P`, not `P`.
- The types are compared by their members, not by the header. If they differ, the program is refused and the message names the first difference: `CXM-module-type: struct P of k2 is not that of k1: member y`.
- Not covered: a `.cx` module and a C module that each define the type, and a `.c` file that is no module and includes the header itself.

### `cx check` warns about functions declared by hand
- A `.cx` file that declares a function which is defined in another file gets `CXM-declared-by-hand`. Nobody compares such a declaration with the function, so a wrong type gives a wrong value. Not reported in this version: a function of a module that is in the program only because another module uses it (`KI-164-01`).

  ```c
  int add(int, int);        /* add is in add.c */
  /* cx check: warning: CXM-declared-by-hand: a6.cx:1: add is defined somewhere else; take it from a module with "#pragma cx use" */
  ```

- How to update: put `#pragma cx module` and `#pragma cx export` into the file that defines the function, and `#pragma cx use` into yours. The program still builds, and the exit status does not change. **A later version refuses such a declaration**; the notes will say so in the version before.

### Names of POSIX headers in `.c` files
- New for `.c` files, on all six targets: `STDIN_FILENO`, `STDOUT_FILENO`, `STDERR_FILENO` (`<unistd.h>`); `S_IRWXU`, `S_IRUSR`, `S_IWUSR`, `S_IXUSR` and the same four names for the group (`S_IRWXG`, `S_IRGRP`, `S_IWGRP`, `S_IXGRP`) and for others (`S_IRWXO`, `S_IROTH`, `S_IWOTH`, `S_IXOTH`) (`<sys/stat.h>`). `gettimeofday` (`<sys/time.h>`), before on macOS only, now builds on Linux and Windows too.
- Not there yet: `S_ISUID`, `S_ISGID`, `S_ISVTX`.
- `.cx` files do not know these names; they use the modules of the library.

## Fixed: correct programs that were refused

- A `;` that ends nothing: after a function, at the start of a file, in a `struct`, and a second one behind a variable of the file.
- A `//` comment that ends with a backslash, in front of `#pragma cx use` or `#pragma cx export`, or of `/*` (`KI-163-01`).

## Fixed known issues

`KI-159-05`, `KI-163-01` and `KI-163-02` are repaired. Details and evidence: `release/known-issues-v0.5.164.md`.
