# GCC 与 Clang 的 CX 宿主驱动

[English](HOST-DRIVERS.md) | 中文

`cx-gcc.com` 和 `cx-clang.com` 用同一套 CX 模块规划器展开 `.cx` 源码，再分别调用 `PATH` 中的 `gcc` 和 `clang` 进行编译、链接。它们不是 `cx.com`，也不内置 GCC 或 Clang。使用已构造的驱动不需要 `unisacc.com`；构造 APE 本身需要引导编译器和打包器。

两个驱动属于宿主引导层纯 C 胶水：只做进程、临时文件与编译编排，不参与分层棘轮，libc 豁免边界记录在 `tests/RATCHETS.md`。

## 从外部项目编译

以下命令适用于 Linux shell。先将 `CX_ROOT` 指向包含两个 `.com` 和 `include/cx.h` 的 CX 检出目录。在另一个项目目录中创建两个文件：

`answer.cx`：

```c
#pragma cx module answer
int answer_value(void) { return 42; }
```

`main.cx`：

```c
#pragma cx use answer
int main(int argc, char **argv) {
    printf("%d\n", answer_value());
    if (argc > 1) puts(argv[1]);
    return 0;
}
```

```sh
export CX_ROOT="$HOME/repos/cx"
sh "$CX_ROOT/cx-gcc.com" main.cx -O2 -o hello-gcc
sh "$CX_ROOT/cx-clang.com" main.cx -O2 -o hello-clang
./hello-gcc
./hello-clang
```

两次运行各打印 `42`。从 CX 仓库根目录调用时可省略 `CX_ROOT`。驱动按以下顺序查找仓库：`CX_ROOT`；`UNISACC_APE_PATH`（unisacc 包壳导出的打包 `.com` 路径，从其目录逐级向上）；驱动自身路径；当前工作目录。从外部目录调用 APE 且这些路径都不含仓库时，显式设置 `CX_ROOT`。`CX_ROOT` 用于定位宿主前导头，不替代项目的 `cxroot.tsv`。

自动搜根失败时，驱动先报告无法读取的 `.cx` 输入，再考虑提示设置 `CX_ROOT`。显式设置的 `CX_ROOT` 无效时，仍报告配置错误。

同一条命令可以列出 `.cx` 和 `.c` 并链接成程序。`-D`、`-include` 等选项对两类源文件都生效，普通 `.c` 不会隐式引入 CX 前导头。含 `.cx` 的 `-c` 调用把模块计划和普通 C 源码合为一个可重定位对象；未指定 `-o` 时，在当前目录生成以第一个源文件命名的 `.o`。

没有 `.c`/`.cx` 源、但有 `.o`、`.a`、`.so` 或汇编输入时，驱动按纯 C 链接转发宿主，并走同一暂存发布：成功替换输出，失败保留旧文件。对象也可与源文件混合在同一次调用中。

只有一个 `.c` 源文件时，驱动直接调用宿主编译器，不加载 CX 前导头，也不需要 `CX_ROOT`。有多个 `.c` 源文件且带 `-c` 时，驱动先把每个翻译单元编译成私有对象，再合并为一个可重定位对象，成功后原子发布；编译或合并失败都保留旧产物不变。宿主编译器对多个源文件加 `-c -o` 会拒绝，驱动在这里则合并成单个对象。没有 `-o` 时，合并对象取首个源文件的基名加 `.o`，写在工作目录。本机 `lnx/x86_64` 构建和与宿主一致的目标使用所选编译器的 `-r -nostdlib`。交叉 `lnx/arm64` 构建使用 `aarch64-linux-gnu-ld -r`，缺失时回退 `aarch64-linux-gnu-gcc -r -nostdlib`；交叉 `win/x86_64` 构建使用 `x86_64-w64-mingw32-ld -r`。驱动在编译任何单元之前先探测可重定位链接器，缺失时带驱动前缀明确拒绝，绝不落到宿主 ELF 链接器。`win/arm64`（其 `ld.lld` 没有 `-r` 模式）、Darwin 目标及其它未知目标按同样方式拒绝。`.c`/`.cx` 混合调用与单源编译保持原有路径。

`--help`（无源文件时也可写成 `-h`）打印驱动用法，不需要源码或宿主编译器。`--version`（也可写成 `-version`）显示 `PATH` 中所用宿主编译器的版本，而不是引导编译器的版本。

没有源文件时，驱动无法识别的选项会报告 `unknown option '-X' (see --help)` 并以 2 退出，不再误报成缺少源码。完全无参数的调用仍报告 `-run requires at least one .c or .cx source file`。驱动会转发的选项，包括 `-DNAME`、`-x c`、`-std=c99` 这类带值或粘连写法，不会被判为未知。

只要任一输入是 `.cx` 源文件（单独出现或与 `.c` 混合），`-save-temps` 都会被拒绝。裸选项与 `-save-temps=obj` 这类附着写法都报告 `CMD: -save-temps is not supported for .cx sources; compile the .c units separately or use unisacc.com`，以 2 退出，且发生在创建任何临时目录之前。CX 管线不是 cc1 加汇编器的两段式，转发该选项只会在工作目录留下随机命名的 `unit*.i`/`unit*.s`（Clang），或者什么都不保存（GCC）。纯 `.c` 调用保持宿主行为，包括宿主自己的中间文件命名。

`-x c` 和 `-x none` 不改变 `.cx` 输入的装载方式：驱动仍经 CX 管线编译它，这两个选项只影响 `.c` 单元选用的宿主语言。与 stdin 路径不同，驱动不会在 `.cx` 输入前后注入或复位 `-x`。

仅 unisacc 支持的选项 `-libneed`、`-dump-tokens`、`--warm`、`-ftrim-libc`、`-fno-trim-libc` 会在调用宿主编译器之前被识别并拒绝，报告 `CMD: option '<opt>' is CX-only; use unisacc.com` 并以 2 退出，不再变成无关的 cc1、汇编器或链接器错误。`-ferror-limit=N` 对 Clang 原样转发，对 GCC 改写为 `-fmax-errors=N`；不带数值的裸写法会被拒绝。

`.cx` 的引号头先在源文件同目录查找，再查显式搜索目录；驱动改写源单元时也一样。可能查同目录头的单元会重新编译，避免新增的同目录头被旧对象缓存遮蔽；只含字面量角括号头的单元仍可复用对象缓存。

## 查看模块计划，或编译后直接运行

```sh
sh "$CX_ROOT/cx-gcc.com" -cx-plan main.cx
sh "$CX_ROOT/cx-clang.com" -run main.cx -- demo
sh "$CX_ROOT/cx-gcc.com" -cx-interface answer.cx
```

`-cx-plan` 只打印模块编译计划，不生成程序。每个位置源都必须存在；缺失时报 `cannot read PATH` 并以 2 退出，不打印任何计划。`-cx-plan` 不写文件，因此 `-o` 会被明确拒绝而不是静默忽略：驱动报告 `-cx-plan` 不写输出，退出 2，且不创建任何文件。`-run` 接受一个或多个 `.c` 或 `.cx` 源文件，先构造临时程序，再执行它；`--` 之后的参数传给程序，上例输出 `42` 和 `demo`。该模式不接受 `-o`。在 Windows 上，临时文件系统必须支持持久 ACL，驱动才能把程序目录的访问权限限定为当前用户和本地系统账户。

### `-run` 二进制缓存

成功的 `-run` 会把程序发布到按用户隔离的缓存；之后完全相同的调用直接重新执行缓存程序，不再重新编译。键包含驱动身份、`--` 之前的全部参数原序、每个源文件内容，以及 `.cx` 模块计划中每个单元的内容。小于 64 KiB 的驱动按内容折入；更大的驱动（尤其是打包后的驱动 APE 本身）改用 stat 身份：路径、大小、mtime 的秒与纳秒、inode 与设备号，因此热跑不再重算数兆字节的哈希。代价是明确的：尺寸与 mtime 都不变的替换不会被察觉；本地重建的驱动 mtime 会变，下一次运行即失效。编译产生的 depfile 会把每个被包含头文件的内容哈希与 stat 身份（大小、mtime 的秒与纳秒、inode）写进该条目的 stamp。命中时先核对 stat 身份：仍一致就直接接受记录的哈希，不再读文件；只有不一致才重读并重算内容哈希。因此即使源文件未变，改头文件也会失效，而只 touch 或写回相同内容仍然命中。大小、mtime 与 inode 都不变但内容不同的替换不会被察觉，与驱动身份是同一取舍。键还会折入每个源文件目录以及每个 `-I`、`-iquote`、`-isystem` 目录的排序文件名集合，因此新出现的同级头文件会改变键并使条目失效。残余缺口只剩出现在这些目录之外（例如系统目录）的头文件。

缓存目录依次取 `$CX_RUN_CACHE`、`$XDG_CACHE_HOME/cx/run`、`~/.cache/cx/run`，以 `0700` 创建。路径中任一已存在组件是符号链接时，本次运行不使用缓存。命中要求缓存程序的 SHA-256 一致，且 stamp 中每个头文件要么 stat 身份一致、要么 SHA-256 一致。发布是原子的（临时文件加 rename）；编译失败不发布任何东西。标准输入源（`-run -`）以及本身带 `-MD`、`-MMD`、`-MF`、`-MP` 的调用不经过缓存。清理单次最多扫描 4096 个条目，先删比最新条目旧 30 天以上的 stamp（自包含 APE 无墙钟），再按最旧优先删除直到总量低于 512 MiB。

`cx tools/check-run-cache.cx --` 覆盖冷跑、热跑、源/模块/头文件改动、失败不缓存、标准输入和两个并发冷跑。

`-cx-interface` 输出第一个源码模块的 CXIF 头，包含公开声明，不含私有函数或函数体。两种查询都不需要宿主编译器。

单个裸 `-` 在纯 C 直通路径上表示标准输入源，可与普通 `.c` 混用。用户未显式给出 `-x` 时，驱动在 `-` 前注入 `-x c`；其后还有输入时再补 `-x none` 复位，因此 `gcc_cx - < main.c` 会把标准输入按 C 编译。`-c`、`-E`、`-S`、`-o` 沿用宿主编译器语义：`-c -` 产出 `./-.o`，`-E -` 输出到 stdout，`-S -o FILE -` 写 `FILE`。该路径之外一律拒绝标准输入：`-` 只能出现一次，不能与任何 `.cx` 输入同现，也不能配 `-cx-plan` 或 `-cx-interface`；每种拒绝都以 2 退出，且发生在创建任何临时目录之前。`-run` 下标准输入被编译期消费，程序启动时标准输入已处于文件末尾，程序看到的 `argv[0]` 为 `-`。

没有构建模式选项时默认执行程序；只构建不执行，请在任何程序参数之前指定 `-o FILE`。没有 `--` 时，源码之后第一个既不是源码也不是 `.s`、`.S`、`.o`、`.a`、`.so` 输入的普通位置参数开启程序尾参；后续参数原样传递，包括 `-o` 和 `--help`。首个程序参数形似选项或输入文件时，请放在 `--` 后。边界之前仍接受编译选项；运行模式下，驱动会在调用编译器前拒绝 `-h`、`--help` 和缺值的选项。

`-E` 处理单个 `.cx` 预处理单元时，默认或指定 `-o -` 时输出到 stdout。`-o FILE` 可放在源码之前或之后，预处理文本只写入 `FILE`，且仅在预处理成功后发布。模块计划含多个单元时在输出前以状态码 2 退出。纯 `.c` 的预处理仍直通宿主编译器。

对 `.cx` 输入，`-M` 和 `-MM` 使用所选编译器扫描整个模块计划，不编译、不链接。它们为合并对象输出一条 Make 规则，默认目标为首个输入的文件基名换成 `.o`，依赖包含所有源码单元及实际读取的头文件。`-MM` 只排除系统头，不排除标准库源码模块；临时编译输入和生成的接口头不会出现在依赖中。`-MF FILE` 将规则写入文件（`-` 表示 stdout），`-MT` 指定原样目标，`-MQ` 按 Make 语法转义目标，`-MP` 只为保留的头文件生成空规则。扫描失败不发布依赖。单源 `.c` 编译仍把依赖选项直接传给宿主编译器。多源纯 C 的 `-c` 合并从每个翻译单元收集依赖，只发布一条规则，目标为合并对象，或显式给出的 `-MF`、`-MT`、`-MQ` 名称；规则列出所有源文件和实际读取的头文件，`-MD` 保留系统头而 `-MMD` 排除系统头，两者同时出现最后一个生效，规则只在合并成功后写出，失败时旧 `.d` 原样保留。

对 `.cx` 的对象构建或链接构建，`-MD` 和 `-MMD` 随实际编译收集同类依赖，只在最终构建成功后写规则。规则目标是构建产物：`-c -o out/one.o` 写 `out/one.d`，`-o app` 写 `app.d`，默认链接写 `a.out.d`（Windows 写 `a.exe.d`）。`-MF`、`-MT`、`-MQ`、`-MP` 沿用上述约定。`-MD` 和 `-MMD` 同时出现时最后一个生效；与 `-M` 或 `-MM` 混用时只扫描依赖，未指定 `-MF` 则写到 stdout。仅对象输入的链接只写一条 `<输出>: <链接输入...>` 规则：未指定 `-MF` 时在输出名后追加 `.d`，因此默认链接写 `a.out.d`；`-MD` 与 `-MMD` 的前置集合相同，因为没有编译步骤可补充头文件；规则只在链接成功后写出，链接失败时旧 `.d` 原样保留。

模块解析、编译、对象合并或最终链接失败时，保留已有构建产物和依赖文件，与是否启用依赖输出无关。链接执行前会检查每个显式 `.o` 输入：不可读文件报告 `CMD: cannot read PATH`，ELF、PE 或 Mach-O 机器类型与所选目标不符时报告 `CMD: PATH targets ARCH but this link is TARGET`，两者都在写出任何产物之前以 2 退出。归档、共享对象和汇编输入暂不检查。每次最终链接（包括不含 `.cx` 输入的纯 C 调用）都先写到私有暂存路径，只在宿主编译器退出码为 0 后改名覆盖目标；链接失败时旧文件逐字节不变。`-MD`/`-MMD` 的依赖文件同样先落暂存目录并在成功后发布，命名沿用宿主规则（`-o app` 写 `app.d`，显式 `-MF` 优先，`-MF -` 仍写 stdout）。目标是符号链接或硬链接数大于 1 时保持 inode，按字节写穿而非替换链接。输出目录不存在时不做暂存，交由宿主编译器按原文报错。驱动无法创建私有编译目录时（例如 `TMPDIR` 指向不存在或不可写的目录），报告 `CMD: cannot create a private compile directory` 并以 2 退出，不会进入编译；`-run` 路径则报告 `CMD: -run failed to start: cannot create a temporary directory`。`-c`、`-E`、`-S`、`-fsyntax-only`、依赖扫描、`-save-temps` 和 `-Wl,-Map` 可能产生多个输出、文本或中间文件，不做暂存。`-o-` 保持宿主编译器的 stdout 形式，不做暂存。

`-S` 将 `.cx` 编成宿主汇编，默认输出到 stdout，指定 `-o FILE` 时输出到该文件。单单元 `-S -o FILE` 与其他输出走同一发布函数，目标在另一文件系统时复制而非因跨设备 rename 失败。在 Linux 上也能合并多个 `.cx` 或混合 `.cx`/`.c` 单元，且保持各单元私有符号隔离：GCC 使用自身 LTO 工具链，Clang 需要 `PATH` 中同主版本的 `llvm-link-<major>`。该链接器无法启动或非零退出时，驱动报告 `cannot run llvm-link-<major>`，给出所需主版本与 `PATH` 提示，以非零码退出，且不留下半成品汇编。

在 Linux 上，`-b TARGET`、`--target TARGET` 和 `--target=TARGET` 均可选择 `lnx/x86_64` 或 `lnx/arm64`。这些选项只构建不运行，并保留 `-E`、`-S`、`-c`。GCC 驱动使用本机 GCC 或 `PATH` 中对应的 GNU 交叉编译器；Clang 驱动使用 Linux GNU 目标和已安装的目标 sysroot、链接器。不支持的产品目标、重复选择目标及与 `-run` 同用都会明确拒绝，不会悄悄产出宿主架构程序。

`-t TARGET` 选择同一工具链，默认将原生汇编写到 stdout，也可用 `-o FILE` 写文件。指定 `-E` 或 `-c` 时保留该模式。输出供宿主汇编器使用，不是 `unisacc.com` 的虚拟 tape 格式。

在 Linux 上，`-b win/x86_64` 和 `--target win/x86_64` 可构建 64 位 Windows PE。GCC 需要 `PATH` 中的 `x86_64-w64-mingw32-gcc`；Clang 以 MinGW 为目标，需要配套头文件、CRT、运行库及链接器。工具链不在默认位置时，按需指定 `--sysroot`、`-B`、`-L`，Clang 还可指定 `--ld-path=FILE`。Linux 驱动不会执行 PE 程序。

Linux 上的 `clang_cx -b win/arm64` 通过 `PATH` 中的 `aarch64-w64-mingw32-clang`（例如 LLVM-MinGW UCRT）构建独立 ARM64 PE。GCC 驱动拒绝此目标。多单元 `.cx` 的 `-c` 需要 `PATH` 中与目标 Clang 主版本一致的 `llvm-link-<major>`，输出一个原生 COFF 对象。该目标不加入五片 APE。

按 SHA-256 验收时，在 Linux 端固定源码和工具链输入，最终用 LLVM-MinGW 链接时显式传入 `-Wl,--no-insert-timestamp`，见 [`check-host-win-arm64.cx`](../tests/conform/check-host-win-arm64.cx)。对实测工具链，仅设 `SOURCE_DATE_EPOCH=0` 不会去掉 PE 时间戳。记录产出 `.exe` 的 SHA-256；原生 Windows ARM64 运行器先核对哈希，再执行同一份文件，不重新编译。

Windows x86_64 切片也接受 `-b win/x86_64` 和两种 `--target` 拼写，使用 `PATH` 中的本机 MinGW 工具链，只构建不运行。Windows 上的其他显式目标会被拒绝。

Linux 上的 `-b osx/x86_64` 和 `-b osx/arm64` 选择 Darwin 交叉工具链。Clang 需要显式 `-isysroot SDK` 或 `--sysroot=SDK`，无系统头的程序可显式使用 `-nostdinc`，并用 `--ld-path=FILE` 选择 Mach-O 链接器。GCC 路线查找 `x86_64-apple-darwin-gcc` 或 `aarch64-apple-darwin-gcc`，不会自动改用 Clang。

## 与 unisacc 的选项对等

宿主驱动识别 `unisacc.com` 文档给出的选项面，但两者后端不同，在该选项面之外的行为也有分叉。

以下选项只存在于 CX，对宿主没有意义。驱动会在启动宿主编译器之前逐个拒绝，打印 `CMD: option '<x>' is CX-only; use unisacc.com` 并以 2 退出，因此不会退化成无关的 cc1、汇编器或链接器错误：`-libneed`、`-dump-tokens`、`--warm`、`-ftrim-libc`、`-fno-trim-libc`、`--tapebin`、`-funit`、`--models`、`--nn-dir`、`--no-external-nn`、`--force-origin`、`--emit-host-symbols`、`--strict-resource-flow`、`--resource-ledger`。

`-version` 与 `--version` 是等价写法。驱动自身处理这两种拼写，不会把任一当作源文件，输出的是 `PATH` 中所选宿主编译器的版本。

有些选项在 unisacc 文档里被描述为接受并忽略，宿主驱动却会真实执行，因为后端就是宿主编译器：`-std=`、`-g`、`-x` 以原生语义交给宿主编译器；`-L`、`-l`、`-O3`、`-Os` 同样保持宿主编译器的搜索路径与优化语义，不做 unisacc 标志的别名归一。

反方向上，`unisacc.com` 侧仍报告 "option not migrated" 的 `-shared`、`-pthread`、`-Wl,...`、`-static`、`-B`、`-Wno-*`、`-m64` 等，在宿主驱动上直接透传并可用。

## 从 Linux 交叉构造用户 APE

```sh
sh "$BOOTSTRAP" "$CX_ROOT/tools/build-cxcc-ape.cx" -- --app \
  "$BOOTSTRAP" "$APE_PACK" "$CX_ROOT/cx-clang.com" targets.tsv app.com main.c
```

`BOOTSTRAP`、`APE_PACK` 和驱动路径须为绝对路径；打包器须支持 `--host-pe`。`targets.tsv` 须包含 `win/x86_64`、`lnx/x86_64`、`lnx/arm64`、`osx/x86_64`、`osx/arm64` 各一行。首列为目标，后续各制表符分隔列为一个原生编译器参数；不做 shell 展开。所有输入文件交给同一个所选驱动，五片全部编译且格式正确才写出 `app.com`。引导编译器只运行构造工具和打包器，不编译用户切片。

## 构造与兼容范围

- [构造命令](../compiler/README.md#gcc-and-clang-host-drivers)从 CX 仓根生成两个 `.com`，每个 APE 有五个切片。Linux x86_64 已原生实跑。Linux ARM64 产物和驱动查询经 QEMU 验证；Windows x86_64 PE 产物和驱动查询经 Wine 验证，两者都不算原生实跑。两个 macOS 切片仅构造；没有 Windows ARM64 切片。
- 驱动内置模块规划器和进程执行层；宿主编译器、`include/cx.h` 及配套头、应用依赖的库源码均外置。`cx-pkgs` 通过项目自己的 `cxroot.tsv` 映射，不随 `.com` 自动安装。
- 这条路径使用宿主 C 编译器的 ABI，不提供 `cx.com` 的产品侧检查保证，也不意味着所有 `cx-pkgs` 包已兼容。例如，`jq-lite` 的依赖闭包曾在 `std/sys/fs.cx` 暴露宿主文件系统 ABI 差异；不把构造成功或基础模块用例通过当作全库验证。

在仓根运行 `cx tests/conform/check-host-drivers.cx --` 可执行 [Linux 双宿主套件](../tests/conform/README.md#linux-host-driver-suite)，验证两套 APE 的运行模式、混合编译和本机自编。部分子检查会进入临时目录；`CX_ROOT` 未设置或为空时，套件会把仓根导出为 `CX_ROOT`，供这些子进程查找 `include/cx.h`。
