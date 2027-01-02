# Host interface v2

Status: accepted direction. The
osx arms of m2_fp_ops stay until v0.5.168.

Base: origin/v0.5.163 = 3cdf62eafb1143c103fcb2792fe6591eb0f736e9.
Evidence: the 21 host sites and 32 target sites counted on the previous
pin 4f34730f still match this base (cx_cli_native_windows 21,
is_win 32). The assignment is now src/cx_tape_front.cx:18733.
Slice model: plans/track-l-thin-slices.md.

North Star: one versioned host table for the compiler process. The shared
front end keeps asking which system the output program is for. It stops
asking which system this process is running on.

Standing rules:

1. Step 1 may compare host_os() == CX_OS_WINDOWS only as a bridge. Step 2
   deletes every such compare. After Step 2, shared code has a host_os
   call count of 0.
2. Criterion 4 is: one fix or one speedup, landed once, is what every
   slice gets. Image size and startup time are records at the end, not
   a core criterion.
3. The two Linux slices fill one table and pass it into shared Tape.
   Boot segment and shared segment are named in section 6.
4. Return codes are in section 5.2. A slot that can return a system
   errno returns only that errno. Its own errors are <= -4096, or the
   process exits 9. A published table has no null function pointer.

## 1. Goal

One struct, CxHostV2, version 2. Each OS slice fills it. Shared Tape
receives the pointer. It does not grow a fourth name family, and it
does not extend the CxHostOps version 1 layout.

## 2. Non-goals

- Do not move the 32 is_win uses in src/cx_tape_front.cx. They read
  TapeRuntime.win (assigned at src/cx_tape_front.cx:18733 on this base).
  That is the target, not this process.
- Do not move f.win_pe, f.darwin, or f.sysv_host. The last name is the
  target image's pointer boundary, not the compiler's operating system.
- Do not add fields to CxHostOps. Magic 0x484F5354 and
  CX_HOSTOPS_VERSION 1 stay. Folded guests already read that layout.
- Do not add a second code generator. Target ABI stays in the Tape
  lowerer and the emitter tables.
- Do not pretend a Darwin or Windows L0 filler exists in this version.
  The struct may name the slots. Only the Linux filler is implemented
  here. The osx arms of m2_fp_ops stay until v0.5.168 (section 8).
- src/cx_main.cx:11261 keeps its target half (win ? &win_rt). Only the
  NUL versus /dev/null half moves, and it moves to null_device, not to
  a host_os compare.

## 3. The four owner criteria

The v0.5.165 baseline measured four areas. This page binds four design
criteria. Size and startup are not among them. They are recorded in
section 12.

C1. Shared code has zero forks on the system this process runs on.
    Preprocess forks on _WIN32, __APPLE__, __linux__, __x86_64__,
    __aarch64__ in the shared compiler, and the 21 cx_cli_native_windows
    calls, move into the filler. The 32 is_win uses stay. They fork on
    the target, which the shared front end must keep.
    Step 1 is not enough for C1. A compare of host_os() == CX_OS_WINDOWS
    in shared code is still a fork on the process system. C1 is met only
    when that call count in shared files is 0. That happens in Step 2.

C2. A system call made by this process goes through one versioned
    interface. Today the process call is src/cx_host_call.cx:40
    (__syscall6) and the L0 op table l0_os_call. Both become
    CxHostV2.syscall. The CLI filler leaves that slot null. Shared code
    has no raw __syscall. Text the compiler emits into a target image
    (src/cx_main.cx:3243 and :3244) stays in the emitter. So does the
    front end's refusal of a program that writes __syscall6 itself
    (src/cx_tape_front.cx:10525). That is target policy, not this process.

C3. A new operating system is a new filler of this table, plus the
    existing boot slice and the existing code-generator slice for that
    target. It is not a new string dispatch in src/cx_main.cx,
    src/cx_tape_codec.cx, or src/cx_embed.cx. Those three files are the
    baseline's non-boot, non-codegen set (37 target-string sites). This
    design adds no site there.

C4. One fix, or one speedup, is landed once in the shared table or in
    the one OS filler, and every slice gets it. The two Linux slices
    (lnx/x86_64 and lnx/arm64) do not each carry a copy of the fix.
    A bug in cache publish, in the null device, or in syscall dispatch
    is repaired in one function. Both Linux slices, and later the
    Windows and Darwin fillers, call that function. Do not paste the
    repair into cx_l0_x64.cx and again into cx_l0_a64.cx. The arch
    slice holds only what the architecture forces (icache flush, the
    arch half of the system-call instruction, arch_kind).

## 4. Version field

CxHostOps version 1 is the wrong layout. Its fields are a guest file
table (fn_open through fn_exit, shared_base). CLI and L0 do not fit in
it. Extending it would make every folded guest read the wrong offsets.

CxHostV2 is a new table.

- magic: uint32_t, value 0x48325632 ("H2V2"). Not 0x484F5354.
- version: uint32_t, value 2. cx_host_v2_validate returns -3 for any
  other value. There is no "version 1 means the old struct" alias
  inside this type.
- os_kind: uint32_t, the system of this process. Values stay
  CX_OS_LINUX 1, CX_OS_DARWIN 2, CX_OS_WINDOWS 3. No second numbering.
  Shared code does not read os_kind after Step 2. The filler writes it.
  A test may read it. Production shared code does not.
- arch_kind: uint32_t, CX_ARCH_X86_64 1 or CX_ARCH_ARM64 2. This is the
  process, not -target.
- cap: uint32_t, sizeof(CxHostV2) at the moment the filler wrote the
  table. A reader whose sizeof is larger refuses a smaller cap (-6).
  A reader whose sizeof is smaller refuses a larger cap (-6). No silent
  tail.

Until the first tag that stores a CxHostV2 inside a guest image, a
layout change is a version bump in this page, not an in-place edit.
After that tag the layout is frozen the way version 1 is frozen.
The capability slots in section 5 are part of version 2 from the first
commit of the struct, so Step 2 does not bump the version when it
starts calling them.

## 5. Struct layout and return codes

LP64 on all six targets. Pointers are 8 bytes. The header is six
uint32_t fields (24 bytes) so the first function pointer is 8-aligned
without a compiler-inserted hole. reserved0 keeps that alignment if a
later field is inserted only by a version bump, not by padding games.

The v2 tail after shared_len supplies the capabilities the first inventory missed:

- default_target chooses the native target, including the architecture of a hosted entry;
- reserved_name rejects device names; path_sep also permits the portable slash;
- private_wait, launch and run_inproc own parent cleanup, quoting and the in-memory runner;
- protects_running_image, ensure_cache, cache_probe and cache_symlink own collection, permissions and link checks;
- last_error, error_text, run_error and sync_error preserve the native diagnostics;
- path_identity, stat_errno and is_symlink serve file aliases, precise timestamps and locked modules;
- map_rw creates the writable image reservation paired with unmap.

The temp_root argument is the candidate index (null skips an entry, an empty string ends the list).
output_busy takes the saved error, before a probe can overwrite it. cache_dir returns the root length or a negative error.
The syscall field remains at byte 368. Public module functions use host_v2, host_v2_init and host_v2_validate_cli/l0:
the cx_ prefix is reserved for the prelude.

Capability slots (null_device through publish_existing) exist so shared
code can stop comparing host_os. They are ordinary function pointers.
A null required slot is a refuse, not a fallback into libc.

```
typedef struct CxHostV2 {
    uint32_t magic;
    uint32_t version;
    uint32_t os_kind;
    uint32_t arch_kind;
    uint32_t cap;
    uint32_t reserved0;

    uint32_t (*host_os)(void);

    const char *(*null_device)(void);
    int (*path_sep)(void);
    const char *(*exe_suffix)(void);
    const char *(*temp_root)(int k);
    int (*random_bytes)(void *buf, int n);
    int (*output_busy)(const char *path, int saved_errno);
    int (*inproc_default)(void);
    int (*cache_verify)(void);
    int (*publish_existing)(const char *path);
    const char *(*temp_fail)(int kind);

    const char *(*self_path)(const char *self, char *path, int cap);
    int (*path_kind)(const char *path);
    int (*replace)(const char *from, const char *to);
    int (*readlink)(const char *path, char *out, int cap);
    int (*create_excl)(const char *path);
    int (*spawn_wait)(const char *path, char **args);
    int (*run_timeout)(const char *exe, const char *file,
                       int seconds, int timeout);
    int64_t (*mono_ns)(void);

    int (*open)(const char *path, int flags, int mode);
    long (*read)(int fd, void *buf, size_t n);
    long (*write)(int fd, const void *buf, size_t n);
    int (*close)(int fd);
    long (*seek)(int fd, long off, int whence);
    int (*stat)(const char *path, long *out_size, int *out_mode);
    int (*chmod)(const char *path, int mode);
    int (*unlink)(const char *path);
    int (*file_id)(int fd, uint64_t *dev, uint64_t *ino);
    int (*cache_dir)(char *out, int cap);
    int (*lock)(int fd);
    int (*unlock)(int fd);

    void *(*alloc)(size_t n);
    void (*free)(void *p);
    void (*exit)(int code);
    int (*write_err)(const void *buf, size_t n);
    uint32_t (*uid)(void);
    int (*map_image)(void *file, void *base,
                     uint64_t text_span, uint64_t text_off,
                     uint64_t ro_span, uint64_t ro_off);
    int (*seal)(void *text, uint64_t text_span, void *ro, uint64_t ro_span);
    void (*icache)(void *p, size_t n);
    void (*unmap)(void *p, size_t n);

    int64_t (*blob_fd)(void *p, uint64_t n);
    void (*anon_on)(int on);
    int (*open_shared)(void *file, int required);
    int64_t (*syscall)(uint64_t op, int64_t a, int64_t b, int64_t c,
                       int64_t d, int64_t e, int64_t f);

    const unsigned char *shared_base;
    size_t shared_len;

    int (*reserved_name)(const char *name);
    int (*private_wait)(void);
    int (*protects_running_image)(void);
    const char *(*sync_error)(void);
    const char *(*default_target)(void);
    void *(*map_rw)(size_t n);
    int (*path_identity)(const char *path, long long *id);
    int (*stat_errno)(void);
    int (*is_symlink)(const char *path);
    int (*cache_symlink)(const char *path);
    int (*ensure_cache)(char *path, size_t root_len, int report);
    int (*cache_probe)(const char *path);
    unsigned int (*last_error)(void);
    const char *(*error_text)(const char *path, unsigned int code);
    void (*run_error)(const char *stage, const char *path, const char *op, unsigned int error, const char *message);
    int (*launch)(const char *path, char **args);
    int (*run_inproc)(const unsigned char *pe, size_t len, int argc, char **argv);
} CxHostV2;
```

syscall matches l0_os_call: one op and six int64_t arguments. No
varargs. The op values stay in facts/cx-host-ops.tsv. The filler reads
that table. Shared code does not embed a system-call number.

temp_fail kind: 1 path too long, 2 mkdtemp failed. The filler returns
the English sentence. Shared code prints that pointer. It does not
branch on the process system to pick the sentence.

publish_existing returns 0 if an existing cache path is a failure, and
1 if it means another publisher won. The filler decides. Shared code
does not.

### 5.1 Validators

- cx_host_v2_validate_cli requires magic, version, cap, os_kind,
  arch_kind, host_os, the ten capability slots (null_device through
  temp_fail), and the eight CLI slots (self_path through mono_ns).
  It does not require syscall, map_image, or seal.
  Step 1 may call a narrower check, validate_bridge, that requires only
  magic, version, cap, os_kind, arch_kind, and host_os. Step 2 deletes
  validate_bridge. After Step 2, validate_cli is the CLI check.
- cx_host_v2_validate_l0 requires the CLI set plus map_image, seal,
  icache, unmap, uid, write_err, cache_dir, lock, unlock, file_id,
  blob_fd, anon_on, open_shared, and syscall.

A null required slot returns the code in the table below. It does not
fall through to libc.

### 5.2 Return codes

These codes are the table's return values. They are not process exit
codes. L0 process exits stay 2 usage, 3 file, 4 header, 5 digest,
6 key, 7 map, 8 shared section, 9 unknown host call, 10 cache. The
filler maps those strings to the table codes when a shared caller
asked. It does not reuse 2..10 as table codes, so the two sets cannot
be confused.

0 done.

Validate, header:

- -1 null table or null required out-pointer
- -2 magic is not 0x48325632
- -3 version is not 2
- -4 os_kind is not 1, 2, or 3
- -5 arch_kind is not 1 or 2
- -6 cap is not sizeof(CxHostV2) as this reader compiled it

Validate, null required slot. validate_cli uses -7 through -25
(host_os, the ten capability slots, and self_path through mono_ns).
validate_l0 also uses -26 through -51. A code below -25 from
validate_cli means the CLI check was not the one called.

- -7 host_os
- -8 null_device
- -9 path_sep
- -10 exe_suffix
- -11 temp_root
- -12 random_bytes
- -13 output_busy
- -14 inproc_default
- -15 cache_verify
- -16 publish_existing
- -17 temp_fail
- -18 self_path
- -19 path_kind
- -20 replace
- -21 readlink
- -22 create_excl
- -23 spawn_wait
- -24 run_timeout
- -25 mono_ns
- -26 open
- -27 read
- -28 write
- -29 close
- -30 seek
- -31 stat
- -32 chmod
- -33 unlink
- -34 file_id
- -35 cache_dir
- -36 lock
- -37 unlock
- -38 alloc
- -39 free
- -40 exit

validate_l0 continues:

- -41 write_err
- -42 uid
- -43 map_image
- -44 seal
- -45 icache
- -46 unmap
- -47 blob_fd
- -48 anon_on
- -49 open_shared
- -50 syscall
- -51 shared_len > 0 and shared_base is null

### 5.3 What a slot may return

validate_* codes (-1 through -51) are not errno, and an OS slot never
returns them. l0_os_call returns the kernel's negative errno as-is.
src/cx_l0_lnx.cx:227 returns -17 for a second anonymous open (EEXIST).
That value must stay -17. It must not be reused as a table code.

Slots that can surface a system errno are: open, read, write, close,
seek, stat, chmod, unlink, lock, unlock, map_image, seal, unmap,
spawn_wait, run_timeout, syscall, output_busy, replace, create_excl.
For an OS failure they return only that negative errno. They do not
translate it into another small negative.

A slot's own failure, which is not an errno, is <= -4096:

- -4096 closed stub (section 5.4). The slot exists and refuses.
- -4097 this build has no filler for the operation (Windows or Darwin
  L0 in this version). Not used for the osx m2_fp_ops arms; those stay
  on the old struct until v0.5.168.
- -4098 clock failed
- -4099 random source refused
- -4100 cache directory refused
- -4101 identity refused
- -4102 replace failed for a reason that is not an errno
- -4103 path missing, when the OS did not already return an errno
- -4104 kind or mode refused, when the OS did not already return an errno
- -4105 exclusive create lost the race, when the OS did not return EEXIST
- -4106 lock not held, when the OS did not return an errno
- -4107 spawn failed, when the OS did not return an errno
- -4108 run timed out
- -4109 map refused, when the OS did not return an errno
- -4110 seal refused, when the OS did not return an errno

An unknown syscall op does not return a code. It exits 9, as l0_host
does today (src/cx_l0_core.cx:213, l0_die of "CXH-unknown-op"). The
syscall slot therefore returns only a system result, or does not return.

L0 open-image strings stay at the L0 edge until the filler maps them:

- "file-missing" -> -4103, or the errno the OS already returned
- "file", "file-mode", "file-size" -> -4104, or that errno

No other negative value is a defined table result. A filler that would
return one returns -4096 instead, and the test fails.

### 5.4 No null slot

A null function pointer does not return -4096. The call crashes, so it
cannot report a code. A published CxHostV2 therefore has no null
function pointer.

- validate_cli and validate_l0 still refuse a null required slot with
  -7 through -51. Shared code calls validate_* before the first use of
  the table. A failed validate is a refuse, and the caller does not
  call the slot.
- The filler also installs cx_host_v2_closed for every slot this build
  does not implement. That stub returns -4096 and does not touch the
  kernel. The CLI build installs it as syscall. The Linux L0 build
  installs the real syscall, not the stub.
- The stub is the backstop for a missed check. It is not permission to
  skip validate_*. A test that publishes a table with a null slot must
  fail in validate_*, before any call.

## 6. Two Linux slices, and the boot boundary

The two Linux slices are lnx/x86_64 and lnx/arm64. They are the two
shipped Linux rows in plans/track-l-thin-slices.md. They share one OS
filler. They do not share an arch slice.

Fill:

- OS filler, one file, used by both slices: the Linux half of what is
  today src/cx_l0_lnx.cx, plus the CLI answers that are the same on
  both architectures (null device, path separator, temp root, cache
  directory, spawn, syscall op check). A fix here is C4: both slices
  get it.
- Arch slice, not copied: src/cx_l0_x64.cx for lnx/x86_64, and
  src/cx_l0_a64.cx for lnx/arm64. Each sets arch_kind, icache
  (l0_arch_flush), and the arch half of syscall (l0_arch_call). It
  does not set null_device, cache_dir, or the op table.
- l0_arch_target stays the image-target constant (TAPE_CXTB_LNX_X64 or
  TAPE_CXTB_LNX_A64). It is not host_os. The OS filler does not read it
  to decide a path separator.

Pass into shared Tape:

- Today the boot slice enters the image with a function, not a table.
  L0Entry is (int64_t, char **, char **, hostfn) and the host function
  is l0_host in src/cx_l0_core.cx, which then calls l0_os_call.
- v2 changes that fourth argument to a pointer to the filled CxHostV2.
  The boot slice fills the table, calls validate_l0, then enters.
  The shared image's first use of the host is validate_l0 on the
  pointer it was given. It does not call l0_os_* by name. Those
  symbols are not linked into the shared image.
- A later CXTB load inside the running image (tape_cxtb_load, and the
  m2 fingerprint load) uses that same pointer. It does not build a
  second CxtbHostOps with geteuid and __mmap. That is why Step 3
  removes both fill sites, not only cx_cxtb_host_ops.

Boundary:

- Boot segment: the L0 files (src/cx_l0_core.cx, src/cx_l0_lnx.cx,
  src/cx_l0_x64.cx, src/cx_l0_a64.cx) and the v2 filler they call.
  It may read the on-disk shared section (members keys, l1.x64,
  l1.a64, l2.tape). It must not contain the preprocessor, the front
  end, or the lowerer. The call that enters L0Entry is the last boot
  instruction.
- Shared segment: everything that entry runs. L1 and L2 Tape, including
  src/cx_tape_front.cx and the shared part of src/cx_main.cx. It sees
  the host only as the CxHostV2 pointer. It must not link l0_os_* or
  execute __syscall6.
- On-disk shared section: the CXSH0001 tail and the named members.
  That is data the boot segment reads. It is not the running shared
  segment. Do not treat a byte in the tail as a license for the shared
  image to call an OS function by name.

The hosted fills that sit on the wrong side of this boundary are
cx_cxtb_host_ops (src/cx_main.cx:9325), m2_fp_ops
(src/cx_main.cx:10349), and the CxtbHostOps parameter of tape_cxtb_load
(src/cx_lower_x64.cx:4050). Step 3 moves only the Linux arms. The osx
arms stay (section 8).

## 7. Name map

Same capability, three old names, one new slot. An empty cell is a hole
to fill, not a rename of something that already exists.

| Slot | cli_host_* | cx_host_* | l0_* |
| --- | --- | --- | --- |
| host_os | cx_cli_native_windows (not in cli_host_*) | CxHostOps.os_kind, written by the filler, not queried | none (l0_arch_target is the image target) |
| null_device | the NUL /dev/null compare at src/cx_main.cx:11261 | none | none |
| path_sep | the separator compare at src/cx_main.cx:9673 | none | none |
| exe_suffix | the .exe compares at 9732 and 9799 | none | none |
| temp_root | the TEMP / TMPDIR compare at 9751 | none | none |
| random_bytes | the /dev/urandom compare at 9765 | none | none |
| output_busy | the ETXTBSY compare at 10179 | none | none |
| inproc_default | the in-proc compare at 10190 | none | none |
| cache_verify | the sha256 compares at 10220, 11087, 11093 | none | none |
| publish_existing | the publish-race compare at 10229 | none | none |
| temp_fail | the diagnostic compares at 9787 and 9791 | none | none |
| self_path | cli_host_path | none | none |
| path_kind | cli_host_kind | fn_stat mode only | none |
| replace | cli_host_replace_output | none | none |
| readlink | cli_host_readlink | none | none |
| create_excl | cli_host_create_new | fn_open has CX_O_CREAT, no exclusive create | none |
| spawn_wait | cli_host_exec_wait | none | l0_os_spawn (does not wait) |
| run_timeout | cli_host_run | none | none |
| mono_ns | cli_host_mono_us (microseconds) | none | l0_os_now (nanoseconds) |
| open/read/write/close/seek | callers use libc | fn_open fn_read fn_write fn_close fn_lseek; whole file is cx_host_read_all / cx_host_write_all | l0_os_open_image l0_os_read l0_os_close; small files are l0_os_read_small / l0_os_write_small |
| file_id | none | none | l0_os_identity |
| chmod | none | fn_chmod | none |
| unlink | callers use unlink | none | l0_os_unlink |
| cache_dir | cx_main reads the environment at 9613 | none | l0_os_cache_dir |
| lock/unlock | none | none | l0_os_lock / l0_os_unlock |
| alloc/free | none | fn_alloc / fn_free | l0_os_alloc / l0_os_free (pages, not a heap) |
| exit | none | fn_exit | l0_os_exit |
| write_err | none | none | l0_os_write2 |
| uid | none | cx_host_uid and m2_fp_uid (CxtbHostOps, not CxHostOps) | none |
| map_image/seal/icache/unmap | none | cx_host_mmap / cx_host_mprotect / cx_host_munmap, and m2_fp_mmap / m2_fp_mprotect / m2_fp_munmap | l0_os_map_image / l0_os_seal / l0_arch_flush |
| blob_fd | none | none | l0_os_blob |
| anon_on | none | none | l0_os_anon |
| open_shared | none | shared_base / shared_len | l0_os_open_shared |
| syscall | none | cx_host_call | l0_os_call; arch slice is l0_arch_call |

Clock unit is nanoseconds. The CLI filler multiplies the old microsecond
clock by 1000 at the edge. Callers of cli_host_mono_us that need
microseconds divide. One slot, not two.

Heap and page map stay separate: alloc/free versus map_image/unmap.
l0_os_free is unmap, not free.

## 8. Migration

Three steps, in this order. Each step deletes the old name in the same
commit. No alias left behind. Each step is red on the unfixed tree
before it is green, and the commit records both runs.

### Step 1. host_os, the 21 sites, as a bridge only

Add the struct, both validators, validate_bridge, and one filler that
answers host_os. That filler is the only new file allowed to test
_WIN32, and only to return CX_OS_WINDOWS or CX_OS_LINUX / CX_OS_DARWIN.
Shared callers do not test _WIN32.

Replace every cx_cli_native_windows call with host_os() == CX_OS_WINDOWS.
This compare is temporary. It is not the end state. Step 2 is the step
that removes it. After Step 2, shared code does not call host_os at
all. That is the host_os == 0 gate: the call count in shared files is
0, not a function that returns 0.

The 21 sites, all in src/cx_main.cx, are the two definitions
(9045 under #if defined(_WIN32) at 8938, and 9334 in the #else) and the
19 calls: 9613, 9673, 9732, 9751, 9765, 9787, 9791, 9799, 10162, 10179,
10190, 10216, 10220, 10229, 10686, 11087, 11093, 11094, 11261.

Behavior does not change in this step. The answer is still the system
of this binary, never -target. On the Linux host the 19 calls stay on
the non-Windows path. A Windows host cell is the proof of the other
constant. Linux does not stand in for it.

Delete both definitions in this step. Do not keep cx_cli_native_windows
as a wrapper.

Do not touch is_win. The line at 11261 changes only the NUL /
/dev/null expression, and only to a host_os compare. Step 2 changes
that expression again, to null_device(). The win ? &win_rt expression
stays in both steps.

Gate for this step: git grep of cx_cli_native_windows in src/ is empty.
git grep of host_os in src/cx_tape_front.cx is empty. The 19 compares
in src/cx_main.cx are still present. That is expected, and it is why
this step does not claim C1.

### Step 2. CLI, and the host_os == 0 cutover

This is the step that makes shared code reach host_os == 0.

Move the eight exports onto the table:

- cli_host_path -> self_path
- cli_host_kind -> path_kind
- cli_host_replace_output -> replace
- cli_host_readlink -> readlink
- cli_host_create_new -> create_excl
- cli_host_exec_wait -> spawn_wait
- cli_host_run -> run_timeout
- cli_host_mono_us -> mono_ns, with the unit change in section 7

Then replace each Step 1 compare with a capability slot. No shared
caller still mentions host_os, CX_OS_WINDOWS, or CX_OS_LINUX.

| Site | Slot after Step 2 |
| --- | --- |
| 9613 | cache_dir |
| 9673 | path_sep |
| 9732, 9799 | exe_suffix |
| 9751 | temp_root |
| 9765 | random_bytes |
| 9787, 9791 | temp_fail |
| 10162 | spawn_wait (the filler chooses exec or the other start) |
| 10179 | output_busy |
| 10190 | inproc_default (CX_NO_INPROC is read in the filler, not in shared code) |
| 10216 | replace returns the errno, or -4102 when the failure is not an errno; shared code prints the slot's text and does not test the process system |
| 10220, 11087, 11093 | cache_verify |
| 10229 | publish_existing |
| 10686, 11094 | the cleaner calls the same slots; the windows flag argument is deleted |
| 11261 | null_device(); the win ? &win_rt half stays |

Gate: git grep of host_os in src/cx_main.cx, src/cx_tape_front.cx,
src/cx_tape_codec.cx, and src/cx_lower_x64.cx is empty. git grep of
cx_cli_native_windows is empty. validate_bridge is deleted.
validate_cli now requires the capability slots. The filler may still
call host_os to write os_kind. That call is not in a shared file.

Callers of the eight old exports are src/cx_main.cx and
src/cx_run_cache.cx (8 host-interface calls in the baseline). They call
the slot. They do not call libc for these eight jobs.

Split src/cx_cli_host.cx. The one preprocess OS fork in that file
becomes two fillers, cx_host_v2_posix.cx and cx_host_v2_win.cx. The
Linux OS answers for both lnx/x86_64 and lnx/arm64 live in one function
in the posix filler (C4). The shared header has zero #if. Delete the
cli_host_* names in this step.

The 6 preprocess OS forks in src/cxmod.c (baseline count) move in this
step, not in step 1 and not in step 3. They are compiler-process file
identity. Before each edit, classify the site as host or target the
same way the 21 were classified. A site that is really about the
program being compiled stays. A site that is host becomes a slot call,
not a host_os compare.

Do not add a field to CxHostOps. cx_host_read_all and cx_host_write_all
may call the v2 slots, or stay on version 1 until a guest no longer
needs them. They are not the merge point.

### Step 3. L0, Linux only

Last, because the failure codes and the clock do not match the CLI.
This step does not put host_os compares back into shared code.
It does not delete the osx arms.

m2_fp_ops (src/cx_main.cx:10349) is not a Linux-only fill. The packager
selects the slice with -DCX_M2_FP_TAPE (tools/ape-attribution.cx:264
to :269):

- 1 lnx/x86_64
- 2 osx/x86_64, and the same function returns TAPE_CXTB_OSX_X64
  (tools/ape-attribution.cx:265, src/cx_main.cx:10350)
- 3 win/x86_64, a separate arm under #if CX_M2_FP_TAPE == 3
- 4 lnx/arm64
- 5 osx/arm64

Choice for this version: do not fill a Darwin L0, and do not delete
the osx arms. They stay until v0.5.168. The win arm stays with them,
because deleting the function would remove it too. Step 3's gate
checks Linux only (values 1 and 4).

What Step 3 changes on Linux:

- The Linux call sites stop passing CxtbHostOps. They pass the CxHostV2
  pointer the image was entered with. cx_cxtb_host_ops
  (src/cx_main.cx:8939 and :9325) is the Linux fill and goes.
- m2_fp_ops stays. The #if CX_M2_FP_TAPE == 2 and == 5 arms, and the
  == 3 arm, are not edited. The Linux arms (1 and 4) call the v2
  table for uid, mmap, mprotect, and munmap. They do not keep a second
  CxtbHostOps for those four.
- tape_cxtb_load (src/cx_lower_x64.cx:4049, CxtbHostOps parameter at
  :4050) keeps that parameter until v0.5.168, because osx/x86_64 still
  passes m2_fp_ops(). The Linux caller does not. A second entry point
  may take CxHostV2; the old entry point stays for osx and win.
  Target checks inside the loader stay target checks. Do not replace
  them with host_os.
- src/cx_tape_codec.cx:1803, the struct, stays while osx and win still
  name it. It is deleted in v0.5.168, not in this step.

Then:

- l0_os_call and cx_host_call become syscall. After this step the only
  __syscall6 executed by this process is inside the Linux filler.
  src/cx_host_call.cx:40 moves there or is deleted.
- l0_arch_call stays in the arch slice and is reached only from that
  filler. Shared code does not call it. lnx/x86_64 and lnx/arm64 keep
  two arch files and one OS filler (section 6).
- Clock: l0_os_now is already nanoseconds. cli_host_mono_us is not.
  The slot is mono_ns. Do not keep both.
- L0 string errors stay at the L0 edge until the filler maps them
  through section 5.2. Do not rename the strings and call that a merge.
- l0_ops[] stays a fact table the filler reads. It does not move into
  src/cx_tape_front.cx.
- Windows and Darwin L0 fillers are out of this version. Their closed
  stub returns -4097. The osx m2_fp_ops arms are not that stub: they
  keep the four functions they have today until v0.5.168.

Gate for this step, Linux only: a build with -DCX_M2_FP_TAPE=1 and one
with =4 do not call cx_cxtb_host_ops, and their m2 path uses CxHostV2
for uid, mmap, mprotect, and munmap. A build with =2 still compiles
m2_fp_ops and still passes it to tape_cxtb_load. git grep of
CxtbHostOps in the Linux filler is empty. git grep of CxtbHostOps in
src/cx_main.cx and src/cx_lower_x64.cx is not required to be empty.
src/cx_main.cx:10349 still exists. src/cx_lower_x64.cx:4050 still names
CxtbHostOps. git grep of __syscall in src/cx_host_call.cx is empty
because that file is gone. git grep of host_os in shared files is still
empty.

## 9. What shared code still branches on

After all three steps the shared front end still branches on the
target. That is required. The 32 is_win sites stay, with the same
reasons as the audit. So do emitter tables that choose PE, ELF, or
Mach-O. C1 forbids a branch on the process system. It does not forbid
a branch on -target.

## 10. Tests

T1. Before step 1, a test calls cx_cli_native_windows and records the
    constant. After the edit the same test calls host_os and expects
    CX_OS_LINUX on this host. The 19 call sites keep their current
    Linux behavior (cache root, temp root, no .exe, /dev/null at
    11261).
T2. A mutant that puts is_win into host_os, or host_os into the
    is_win assignment at src/cx_tape_front.cx:18733, must be killed. The two answers
    are not interchangeable: one is this binary, one is -target.
    A second mutant, after Step 2, puts host_os() == CX_OS_WINDOWS
    back into src/cx_main.cx. The host_os == 0 grep must kill it.
T3. Step 2: the eight CLI jobs have the same results as cli_host_* on
    Linux, including replace, exclusive create, and exec_wait. The
    microsecond-to-nanosecond edge has one test that a 1 us clock
    reading becomes 1000 ns, and that a caller that still wants
    microseconds divides. Each capability slot in the Step 2 table has
    one Linux result (null device is /dev/null, path_sep is '/',
    exe_suffix is empty, cache_verify is on).
T4. Step 3: tools/check-l0.cx still matches facts/cx-host-ops.tsv.
    A call that used cx_host_call is refused by validate_cli on the CLI
    table. If the caller skips validate and calls the closed stub, the
    stub returns -4096 and does not crash. It succeeds only through
    validate_l0, and the syscall slot then returns a system errno or
    exits 9. tape_cxtb_load still takes CxtbHostOps for osx/x86_64.
    m2_fp_ops remains. A -DCX_M2_FP_TAPE=2 build still selects
    TAPE_CXTB_OSX_X64. Both Linux slices enter a shared image with one
    CxHostV2 pointer;
    a test that the lnx/arm64 arch slice does not define null_device
    fails the build if it does (C4).
T5. C1 check, added to cx-lint or to the existing platform-if rule:
    src/cx_main.cx, src/cx_tape_front.cx, and src/cx_tape_codec.cx have
    zero #if on _WIN32, __APPLE__, or __linux__. The fillers are the
    allow list, and the allow list is those filler files only.
    After Step 2 the same check counts host_os calls in those files
    and requires 0.

## 11. Landing

This file is the draft. It does not land until cc accepts the struct,
the version rule, the host_os == 0 cutover in Step 2, and the three-step
order. No product edit starts from this page before that acceptance.
The implementation commits belong on the version branch only after
that, and they do not start in the shared checkout ahead of the version
worktree.

## 12. Records, not criteria

Image size and startup time are written down. They are not C4, and they
are not a gate this page adds. plans/track-l-thin-slices.md already
rules: no new size ratchet, cold start reported with no threshold.

Baseline to record beside each step, same host, same method as the
v0.5.165 count:

- public v0.5.162 cx.com: 7101536 bytes, 13 ms to --version
- 4f34730f Linux x86_64 self-host image: 3081912 bytes

host_os may cache its answer after the first call. The table is not on
the lowerer's per-instruction path. A larger image or a slower startup
is reported. It does not by itself reject the step. A ruling is required
only if an existing ratchet, already in facts/, would refuse the image.
This page does not add that ratchet.
