# `cx` CLI 与库包管理规范（`v0.2.0` 目标规格）

[English](CLI-AND-PKG-SPEC.md) | [架构蓝图](BLUEPRINT.md)

> **文档定位：** 定义 `cx.com v0.2.0` 面向用户与 AI Agent 的命令行交互界面、单文件脚本直跑机制以及对接 `partnernetsoftware/cx-pkgs`（`std/` + `pkgs/`）的 `cx.toml` / `cx.lock` 包管理协议。

---

## 1. 四项核心设计目标

1. **彻底消除 `--` 参数陷阱：** 在 `unisacc v0.1.x` 中，`sh ./unisacc.com tool.cx -o out.txt` 若漏写 `--`，不仅会把 `-o` 误判为编译器输出开关覆盖文件，还会导致每次业务参数变化都使 7 ms 热缓存失效（退化为数秒全量重编）。`cx v0.2.0` 用显式子命令天然隔离编译器选项与业务参数。
2. **彻底告别手工软链与手写 `cxroot.tsv`：** 用户与 Agent 在任意目录写代码不再需要手工 `ln -sfn` 建软链或手写 `CXROOT1` 映射表。`cx` 自动管理全局内容寻址缓存 `~/.cache/cx/pkgs`，并在内存/缓存层自动合成模块根映射表。
3. **保留离线锁死与高安全内网模式：** 针对编译器自举与 FinTech 生产环境，内置 `cx pkg vendor` 与 `cx pkg verify --offline`，沿用 `ext-package-pin.cx` 已验证的双重 SHA-256 证据模型。
4. **对外收敛为极简三层心智：** 隐藏内部研发的五套编号（`L0–L4`、`cx-L0..L3`、`T1–T5`、四环 `K/S/X/A`、车道 `A/B/C`），对外统一只讲三层：**`std`（内置标准层） → `pkgs`（官方/垂直扩展包） → `app`（用户应用）**。

---

## 2. 统一子命令规范（`cx`）

```text
cx <子命令> [编译选项] <目标文件或目录> [业务参数...]
```

| 子命令 | 调用示例 | 行为约定 |
|---|---|---|
| **`cx run`** | `cx run [选项] <file> [file...] [--] [args...]` | 编译并运行多个源文件。首文件后的连续 `.c`、`.cx`、`.o` 路径作为编译输入；`--` 结束输入列表且不转发，否则从首个非输入参数开始原样转发给 `main`，不计入编译缓存键。旧式 `cx -run` 不带 `--` 时，不存在的源码形路径也会开始程序参数列表。 |
| **`cx build`** | `cx build <file.cx> -o <bin> [--target <os/arch>]` | 免外部链接器，直出 `{lnx, osx, win} × {x86_64, arm64}` 六目标零依赖原生可执行文件（ELF / Mach-O / PE）。 |
| **`cx check`** | `cx check FILE...` | cx 的 lint。对文件及其用到的全部模块做预处理、语法和类型检查，报告模块、可见性与安全错误，不生成可执行文件。它只写前端缓存，即运行缓存目录下的 `fe/`（`CX_FE_CACHE=0` 关闭，`cx cache clean` 清空）；写不了时照常检查。多个文件按一个程序检查；不接受目录。文件被接受时退出码为 0。`.cx` 文件手写声明了函数，而本文件和它用到的模块里都没有定义时，给出带文件和行号的警告（`CXM-declared-by-hand`），退出码仍为 0。 |
| **`cx test`** | `cx test [PATH]` | 自动发现并运行 `*_test.cx` 与 `*_test.c` 测试文件，默认带 88 秒有界超时与结构化回执输出。 |
| **`cx pkg`** | `cx pkg <init\|add\|remove\|lock\|verify\|vendor>` | 对接 `partnernetsoftware/cx-pkgs`（及可选私有 L2 源），管理 `cx.toml` 与确定性锁文件 `cx.lock`。 |
| **`cx self-update`** | `cx self-update [--version vX.Y.Z]` | 从 `partnernetsoftware/cx` 官方 Release 拉取 `cx.com` 与 `SHA256SUMS.txt`，完成哈希核验后原子替换升级。 |

### Lint：一件事，两部分

在 cx 里 lint 只有一个意思：源文件提交前必须满足的要求。它分两部分。

| 名字 | 管什么 | 在哪里跑 |
|---|---|---|
| `cx check` | 语言本身：编译器对文件及其模块的检查 | 任何地方，所有 cx 用户都能用 |
| `cx-lint` | 编译器不知道的仓库规矩，例如 L0 之外不许直接写系统调用 | 仓库的检查门或提交钩子 |

对所有 cx 程序都成立的规则放进 `cx check`；各仓的 `cx-lint` 只留自己的规矩。
用 `--check` 构建的程序输出里的 `cx-check:` 是运行时错误报告，不是 lint。

### 构建计时

设置 `CX_TIMING=1` 后，成功生成可执行文件时在 stderr 输出五条 `CX_TIMING`
记录：`preprocess`、`parse`、`lower`、`link` 和 `total`，以整数微秒（`elapsed_us`）
计。预处理含模块规划，总耗时从模块规划起算至可执行文件输出。默认后端不拆分解析
与降级：`parse` 标记 `combined=lower`，耗时归入 `lower`。禁用时不输出计时，
stdout 和产物不变。另有两行 `fe-cache kind=M` 和 `kind=U`，给出从前端缓存取到多少；`cx check` 只打印这两行。
`cx run`、`cx check` 和仅预处理的请求不计时。

### 向后兼容过渡期约定

内部诊断开关 `CX_CLI_INVENTORY=1` 在请求通用帮助时仅向 stderr 列出解析表条目，不是命令行选项，也不改变 stdout 上的帮助文本。

当检测到传统调用形态（如 `cx -c`、`cx -S`、`cx -cx-plan` 或 `sh ./cx.com file.cx -- args`）时，`cx.com` 在 `v0.2.x` 周期内完整保留原 `unisacc` 驱动解析逻辑，确保现有 Agent 舰队脚本零修改平滑过渡。

---

## 3. 声明式工作区与确定性包锁定（`cx.toml` + `cx.lock`）

### 3.1 `cx.toml`（项目清单）

```toml
[package]
name = "market-feed-auditor"
version = "0.1.0"
min_cx = "0.2.0"

[registries]
default = "https://github.com/partnernetsoftware/cx-pkgs"
# 可选挂载公司私有 L2 源（承载 FinTech 专有连接器与内部舰队组件）：
# pn = "https://github.com/partnernetsoftware/pn-cx-pkgs"

[dependencies]
"http.httpc" = "0.1.0"
"net.ws" = "0.1.0"
"tsvx.table" = "0.1.0"
"sqlite.db" = "0.1.0"
```

### 3.2 `cx.lock`（内容寻址确定性锁文件）

由 `cx pkg add` / `cx pkg lock` 读取 `cx-pkgs/index.tsv` 自动解析传递依赖并生成，采用与生态一致的严格排序 TSV 格式（零解析膨胀、微秒级核验）：

```tsv
CXLOCK1
pkg	ver	registry	commit	path	sha256	deps
crypto.aes	0.1.0	default	a854215000000000000000000000000000000000	pkgs/crypto/aes.cx	ecd789c8112156d8178f929539ce09452e29ac35bb7526f1c9c11013497354ce	-
http.httpc	0.1.0	default	a854215000000000000000000000000000000000	pkgs/http/httpc.cx	24580fde4095cf71cb0a4be2ef5f3b0784ab1d1d853c0fa9423fd16932b56b45	http.httperr,http.httpurl,http.x509chain,http.tlsconn
```

### 3.3 模块解析与 `.tlib` 预编译缓存联动流程

1. **`std.*` 内置标准层：** 直接从 `cx.com` 内嵌的 `std` 镜像解析（版本与哈希在发版时锁定于 `std.lock.tsv`），零网络、零外部文件依赖。
2. **工程模式（存在 `cx.toml`）：** `cx` 按 `cx.lock` 校验 `~/.cache/cx/pkgs/<sha256>/` 中的源码字节，底层自动生成内存态 `CXROOT1` 路由表，并优先链接匹配 `(cx_sha, target, pkg_sha)` 的 `.tlib` 预编译磁带库，实现大型 TLS/HTTP/SQLite 依赖的亚秒级冷启动链接。
3. **任意目录单文件脚本模式（无 `cx.toml`）：** 放在临时目录的单个 `.cx` 脚本可直接 `use` 全部 `std.*` 模块；若文件头声明行内依赖注释（如 `// cx:dep http.httpc@0.1.0`），`cx run` 自动从全局缓存解析并锁定，体验比 Python 单脚本更轻便。
4. **内网离线固化模式（`cx pkg vendor`）：** 将锁定包源码与清单一键物化至项目 `./vendor/` 目录，支持 `cx pkg verify --offline` 无网双重哈希核验，满足实盘生产服务器隔离要求。
