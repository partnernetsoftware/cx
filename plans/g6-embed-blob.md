# G6 (v0.5.137): linker embeds program-supplied resource blocks

Status: approved by 2:cc (rulings a-c in section 7), implementation starts when v0.5.137 opens.
Ruling basis (2:cc): the compiler no longer *generates*
icons, version info or manifests; the linker places a program-supplied byte block as-is
(PE .rsrc, ELF note, and any named section such as Mach-O __TEXT,__info_plist). The resource
compiler is a cx-pkgs package
(Claude line). The current default VERSIONINFO + UTF-8 manifest stays until that package
ships, and then becomes one of its default blocks.

## 1. What exists (origin/v0.5.136 a02c8705)

- `src/cx_pe64.cx` `p_resources`: fixed 4096-byte .rsrc with two leaves, RT_VERSION 16/1/0x409
  (`p_version`, fields from `--versioninfo KEY=VALUE`, `cx_pe64_set_versioninfo`) and
  RT_MANIFEST 24/1/0x409 (asInvoker + activeCodePage UTF-8).
- `src/cx_tape_codec.cx` `pe64_rsrc_manifest`: tape PE writer, one RT_MANIFEST leaf only.
- `src/cx_macho.cx`: fixed load commands, no `__info_plist`. `src/cx_elf64.cx`: one PT_LOAD,
  no PT_NOTE.
- Gates: `tools/check-pe-versioninfo.cx`, `check-pe-hygiene.cx` (cx.com outer PE), `check-pe-shape.cx`.

## 2. Interface (one flag, format chosen by target)

`cx build --embed KIND=FILE` with KIND `rsrc` or `note` (the two blocks the image container
itself lays out specially), and `cx build --embed section:NAME=FILE` for raw bytes in a named
section. The same requests come from source (section 2.1); both go through one mechanism.
A KIND that does not match the target, or the same KIND or section name given twice (flag,
pragma, or one of each), is an error with its own exit code and message.

| target | KIND | FILE format | placed as |
|---|---|---|---|
| win/x86_64, win/arm64 | `rsrc` | Win32 `.res` (RESOURCEHEADER records, what rc/llvm-rc/windres emit) | .rsrc section; linker builds only the directory tree and data entries (RVAs), payload bytes copied unchanged |
| any | `section:NAME` | any bytes, content not inspected | the named section, bytes unchanged (macOS Info.plist: `section:__TEXT,__info_plist`) |
| lnx/* | `note` | one or more complete ELF note records (namesz, descsz, type, name, desc; 4-aligned) | `.note.cx` section + PT_NOTE, bytes unchanged |

Why `.res` and not a raw .rsrc: .rsrc holds RVAs, so a raw block is not position independent.
`.res` is the standard relocatable form; turning it into the directory tree is layout, not
content generation. No other format is parsed.

Refusals (each with a distinct error code; message names the rule):
- KIND not valid for the target; KIND repeated; `--embed rsrc` together with `--versioninfo`.
- Missing or unreadable FILE; FILE larger than `CX_EMBED_MAX_BYTES` (named constant,
  8 MiB = 8388608; over-cap refusal, listed in `tools/check-tool-caps.cx`).
- `.res`: first record must be the 32-byte empty header; every record has DataSize/HeaderSize
  inside the file, HeaderSize >= 32, header and data DWORD-aligned, TYPE and NAME each either
  0xFFFF+id or a NUL-terminated UTF-16 string that ends inside the header.
- ELF note: each record's namesz/descsz with 4-byte padding must stay inside the file and the
  records must cover the file exactly (no trailing bytes).
- section: the name must be valid for the target (PE: 1..8 bytes; Mach-O: `SEG,sect` with
  each part 1..16 bytes; ELF: 1..255 bytes, no NUL), and names the linker owns are refused;
  the content is not inspected (an Info.plist is a plain section of raw bytes; no plist
  format check). The size cap applies.

Out of scope: macOS entitlements (they belong to code signing).

### 2.1 Source channel (T5 channel, freeze-spec 3.2i)

All forms below and `cx build --embed KIND=FILE` feed one request table (KIND or section
name -> file, image settings); flag and pragma for the same key conflict with an error code.
Paths are relative to the source file that holds the pragma.

| pragma | meaning |
|---|---|
| `#pragma cx embed rsrc "file"` | PE `.res` block (section 2 rules) |
| `#pragma cx embed note "file"` | ELF note records (section 2 rules) |
| `#pragma cx embed section "name" "file"` | raw bytes into a named section (e.g. `__TEXT,__info_plist`); name rules as in section 2, reserved names the linker owns (`.text`, `.rsrc`, `__TEXT,__text`, ...) refused; content not inspected |
| `#pragma cx image subsystem gui\|console` | PE OptionalHeader.Subsystem 2 or 3; other targets: error code (no meaning) |
| `#pragma cx image stack 8M` | main-thread stack reserve: PE SizeOfStackReserve; ELF PT_GNU_STACK size; Mach-O LC_MAIN stacksize; suffixes K/M, page-aligned, named min/max constants, out-of-range refused |
| `#pragma cx image output exe\|shared` | executable or shared library; `shared` refused with an error code on targets where the backend has no shared output yet |

Defaults when absent: today's values (console subsystem, current stack reserve, exe), so the
byte-identical gate of section 3 also covers these keys. Each pragma gets red-first cases, the
bad-value family (unknown word, bad size suffix, below min, above max, wrong target), and
read-back on the native cells.

## 3. Defaults and merge (PE)

- Without `--embed`: output byte-identical to today. A gate builds the reference programs on
  all 6 targets with the new compiler and compares them byte for byte to the previous
  compiler's output.
- With `--embed rsrc`: user entries are used; a user RT_MANIFEST replaces the default
  manifest as a whole, otherwise the default RT_MANIFEST 24/1 is kept (argv UTF-8 depends on
  it); a user RT_VERSION replaces the default version info. The rules are written in the docs
  and in `cx build --help`.
- When the cx-pkgs resource compiler ships, its `default.res` must equal the compiler default
  byte-for-byte (oracle test in the package); after that the compiler default can be removed
  in a later version by a separate design.
- cx.com's own outer PE (APE pack) is untouched; `check-pe-hygiene` stays the guard.

## 4. Backends

Both PE writers (default `cx_pe64.cx`, tape `cx_tape_codec.cx`) share one .res-to-.rsrc
layout routine (moved into one module, used by both), so `--via-tape` gives the same .rsrc.
Mach-O: add one section in `__TEXT` (bump the segment's nsects, keep page layout) and resign
the ad-hoc code signature after placement (tape images). ELF: add PT_NOTE + section header.
Sizes go through `cx_pe64`/`cx_macho`/`cx_elf64` layout code only; no new platform `#if`.

## 5. Tests (T1 red first, T2 family, T5 mutant)

- `tools/check-embed-blob.cx` + gate row: for each of the 6 targets build a hello with
  `--embed`, parse the output with the existing P9 readers (`tools/p9-elf64.cx`,
  `tools/p9-macho.cx`, `tools/pe-shape.cx`) and compare the placed bytes to FILE exactly;
  check the PE resource directory (types/names/langs, data entry RVAs inside .rsrc, sizes).
  Family: 0, 1, many entries; string and integer type/name ids; odd payload lengths;
  max-size-1 and over-cap; each refusal above; with and without `--via-tape`.
- Bad input family: one case per refusal class above (each `.res` rule, note size/padding/
  trailing bytes, section name per target (PE 9 bytes, Mach-O part of 17 bytes or no comma,
  ELF empty, reserved name), cap and cap-1, KIND mismatch, KIND or section repeat,
  pragma + flag).
- Native read-back on the CI cells: Windows through the resource API
  (FindResource/LoadResource), macOS `otool -s __TEXT __info_plist`, Linux `readelf -n`.
- Mutants, each killed by `check-embed-blob` alone: `.res` validation accepts a DataSize past
  the end of the file; directory points one entry off; PT_NOTE omitted; Mach-O nsects not
  bumped.
- Red run: current compiler refuses `--embed` (unknown option) -> all cases red.

## 6. cx-pkgs resource compiler (separate wave, Claude line)

`pkgs/rescomp`: `.ico` -> RT_ICON + RT_GROUP_ICON; VERSIONINFO from a TSV; manifest with
dpiAwareness PerMonitorV2, supportedOS GUIDs, activeCodePage UTF-8; writes `.res`. Also
Info.plist writer and ELF note builder. Its own tests plus the default-block oracle above.

## 7. Rulings (2:cc)

a) One flag `--embed KIND=FILE` plus `#pragma cx embed KIND "FILE"` (path relative to the
   source), same mechanism; KIND/target mismatch and repeated KIND are errors with codes.
b) PE merge rule as in section 3; written in docs and `cx build --help`; a gate keeps output
   without `--embed` byte-identical.
c) Cap is the named constant `CX_EMBED_MAX_BYTES` (8 MiB) with an over-cap refusal; strict
   input validation per section 2, a case per bad-input class, and at least one of the four
   mutants hits validation.
d) T5 channel (freeze-spec 3.2i): `embed rsrc|note`, `embed section`, `image subsystem`,
   `image stack`, `image output`, one mechanism with `--embed` (section 2.1).
e) No plist KIND and no plist format check: the base only knows the blocks the container lays
   out specially (rsrc, note); an Info.plist is `section:__TEXT,__info_plist` with raw bytes.
   Section names and the size cap are still validated.

## Implementation notes (deviations from the design above)

- Defaults on the `--embed rsrc` path equal each writer's own no-embed defaults: the default PE
  writer keeps its manifest and its VERSIONINFO, the Tape PE writer keeps its manifest only.
  The two backends therefore produce the same .rsrc tree only when the .res carries RT_VERSION.
- Mach-O `__TEXT,*` sections occupy whole 16 KiB pages after the code page run. Both code
  generators move their __DATA base by `embed_macho_text_pages()` (zero without a request),
  because the default backends address __DATA at a fixed distance from the code.
- Module exports drop the `cx_` prefix (reserved for the prelude): `embed_*`, `image_*`.
- A section file may be empty; it gets a zero-size header and no raw data.

## Writer defaults (kept for every item a request does not set)

| Writer | RT_MANIFEST | RT_VERSION | Subsystem | Stack | Covered by (check-embed-blob case) |
|---|---|---|---|---|---|
| default PE (`src/cx_pe64.cx`) | built-in asInvoker + UTF-8 manifest | built-in VERSIONINFO (with `--versioninfo` fields) | 3 console | reserve 0x1000000 | pe-rsrc-one, pe-rsrc-zero (pe_defaults_match), identity-default-pragmas |
| Tape PE (`tape_image_pe64`) | same built-in manifest | none | 3 console | reserve 0x100000 | pe-rsrc-one, pe-rsrc-zero (pe_defaults_match), identity-default-pragmas |
| ELF (default and Tape) | - | - | - | no PT_GNU_STACK | elf-note-one-default-stack, identity-default-pragmas |
| Mach-O (default and Tape) | - | - | - | LC_MAIN stacksize 0 (system default) | macho-info-plist-default-stack, identity-default-pragmas |
