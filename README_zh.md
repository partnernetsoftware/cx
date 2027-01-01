[英文](README.md) | 中文

<!--
维护：README.md 与 README_zh.md 保持相同的章节 ID、顺序、链接目标和表格行；在同一提交中更新。
-->

<a id="what"></a>
# cx

**`cx` 是单文件 C99 编译器，默认直接运行你的程序。** 一个可移植的 `cx.com` 在内存中编译 C99
和 `.cx` 方言并运行，也能为六个目标（Linux、macOS、Windows x x86_64、arm64）写出原生 ELF、
Mach-O 和 PE 可执行文件。它自带启动代码和标准库，不需要外部工具链，并能编译自身。

源码版本：[`VERSION`](VERSION)。每个版本的变更和已知问题在 [`release/`](release/)；下载见
[GitHub Releases](https://github.com/partnernetsoftware/cx/releases)。使用某个版本前请读它的
**Known issues** 一节。之后发现的错值问题会补进去，并写明实测的受影响版本和目标。

<a id="start"></a>
## 安装与使用

```sh
curl -fsSL https://github.com/partnernetsoftware/cx/releases/latest/download/cx.com -o cx.com
sh cx.com --install          # 校验 SHA256，装到 ~/.local/share/cx-lgc/v<VER>/，并链接 ~/.local/bin/cx
```

> Agents: start at https://github.com/partnernetsoftware/cx-pkgs/blob/main/docs/AGENT-GUIDE.md

没有子命令时，`cx` 接受常见 C 编译器的选项；唯一的区别是默认动作为编译后运行：

```sh
cx hello.c                   # 在内存中编译并运行（同 tcc -run）
cx hello.c -- arg1 arg2      # 程序参数写在 -- 之后
cx -DDEBUG=1 -I include app.c -- --verbose
cx -o hello hello.c          # 为本机写出可执行文件
cx -b win/arm64 -o hello.exe hello.c   # 交叉编译
cx -E file.c                 # 只做预处理
```

会改变程序含义的选项（`-D -U -I -E -o` 与 `-x c`）与 gcc 相同；cx 尚未实现的选项以退出码 2 拒绝，
绝不忽略。`-O0 -O1 -O2 -O3 -Os -Og`、`-g`、警告选项 `-W...`、`-std=c99`、`-pedantic`、`-pipe` 接受但不起作用；
`-Ofast`、`-Wl,...` 等会被拒绝。也可以用子命令：`cx run`、`cx build`、
`cx check`、`cx test`、`cx fmt`、`cx pkg`、`cx cache clean`。`cx --help` 列出全部。

运行缓存（`~/.cache/cx/runcache`、`%LOCALAPPDATA%\cx\runcache` 或 `CX_RUN_CACHE_DIR`）每 15 分钟最多清理一次，在编译之后进行：
先删 30 天未用的程序，再按最久未用的顺序删，直到总量不超过 `CX_RUN_CACHE_MAX_MB`（默认 1024），
程序个数不超过 `CX_RUN_CACHE_MAX_ENTRIES`（默认 4096）。间隔可用 `CX_RUN_CACHE_GC_INTERVAL` 设定，单位是秒。
正在运行的程序和最近 20 分钟内用过的程序保留。`cx cache clean` 立即清空，只保留正在运行的程序。

前端缓存（同一目录下的 `fe/`）保存编译器从库模块（`std/` 和 `pkgs/`）读出的内容，`cx check` 和编译不必重读。文件改了就重新读；开不开缓存，
输出都一样。它最多占 `CX_FE_CACHE_MAX_MB`（默认 256），30 天没用的条目会删除，`cx cache clean` 也会清空它。`CX_FE_CACHE=0` 关闭。

<a id="arms"></a>
## 两臂一库

| 产品 | 是什么 | 安装位置 |
|---|---|---|
| `cx.com`（逻辑臂，日后改名 `cx-lgc.com`） | [`src/`](src/) 中手写的编译器；默认使用 | `~/.local/share/cx-lgc/<tag>/` |
| `cx-nn.com`（nn 臂，实验） | 由事实表生成的编译器 | `~/.local/share/cx-nn/<tag>/` |

两臂共享库和测试，哪一臂在某件事上更好就用哪一臂。库在
[partnernetsoftware/cx-pkgs](https://github.com/partnernetsoftware/cx-pkgs)（`std/` 与 `pkgs/`），
由 [`std.lock.tsv`](std.lock.tsv) 钉在一个提交上。nn 臂起源的 `unisacc` 仓已封存，只读。

<a id="index"></a>
## 接下来读什么

| 文档 | 用途 |
|---|---|
| [`prd.md`](prd.md) | cx 是什么、仓库地图、测试集、当前状态、路线 |
| [`AGENTS.md`](AGENTS.md) | 修改本仓的所有人（人和代理）须遵守的规则 |
| [`plans/north-star.md`](plans/north-star.md) | 目标 D1-D12 及其度量 |
| [`plans/`](plans/) | 每份设计一个文件（P2 命令行 ... P9 libc 转发、质量、复用、测试） |
| [`docs/CLI-AND-PKG-SPEC.md`](docs/CLI-AND-PKG-SPEC.md) | 命令行、`cx.toml` 与 `cx.lock` |
| [`docs/HOST-DRIVERS.md`](docs/HOST-DRIVERS.md) | 用 gcc 或 clang 作为 `.cx` 的宿主编译器 |
| [`docs/BLUEPRINT.md`](docs/BLUEPRINT.md) | 产品定位 |
| [`spec/`](spec/) | `.cx` 语言、安全模型、tape 格式 |
| [`facts/prepush-gates.tsv`](facts/prepush-gates.tsv) | 推送前必须通过的全部检查 |
| [`release/`](release/) | 各版本的发布说明与记分板 |

<a id="windows-signing"></a>
## Windows 签名

在 `main` 上手动触发 `release-sign-publish.yml`。默认 `mode=sign-only`，
输入版本分支 `branch`（vX.Y.Z）、分支头完整提交 `source_sha` 和该次推送
成功的 APE Matrix 运行 `candidate_run_id`。在同一冻结提交上留空 `tag`
手动触发一次 APE Matrix，把不同的运行编号填入 `tape_freeze_run_id`。
签名工作流的 `tag` 留空。控制器核验构建、六份原生测试收据和两份
Tape 三轮冻结中位数后才签名。

`release-signing` 环境只允许 `main` 分支，不允许标签。代理使用专用应用
`cx-release-signing` 和证书配置 `minicon-public` 自主签名，无需人工审批。
同一签名文件通过 Authenticode、Defender 和六端原生检查后，从
`reviewed-rc-<source_sha>-<attempt>` 下载 `cx.com` 离线验收。此步不创建发布。

公开时在相同 `main` SHA 上再次调度 `mode=publish`，沿用原输入，补充受保护的
同名附注标签 `tag`（剥离后须为 `source_sha`）、`rc_run_id` 和已验收文件的
`approved_sha256`。原运行制品须仍可下载。控制器执行发布门，核对签后字节和收据，
验证远端草稿资产后原样公开，不重签、不覆盖已公开版本。仅通过资格检查不会发布；
`release_eligible` 不是发布开关。

<a id="license"></a>
## 开源许可

采用 [MIT](LICENSE-MIT) 或 [Apache-2.0](LICENSE-APACHE) 双重许可（任选其一）。
