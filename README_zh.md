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
`cx check`、`cx test`、`cx fmt`、`cx pkg`。`cx --help` 列出全部。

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
| [`prd.md`](prd.md) | cx 是什么、仓库地图、测试集、当前状态、路线摘要 |
| [`AGENTS.md`](AGENTS.md) | 修改本仓的所有人（人和代理）须遵守的规则 |
| [`plans/north-star.md`](plans/north-star.md) | 目标 D1-D12 及其度量 |
| [`plans/roadmap.md`](plans/roadmap.md) | 接下来几个版本 |
| [`plans/`](plans/) | 每份设计一个文件（P2 命令行 ... P9 libc 转发、质量、复用、测试） |
| [`docs/CLI-AND-PKG-SPEC.md`](docs/CLI-AND-PKG-SPEC.md) | 命令行、`cx.toml` 与 `cx.lock` |
| [`docs/HOST-DRIVERS.md`](docs/HOST-DRIVERS.md) | 用 gcc 或 clang 作为 `.cx` 的宿主编译器 |
| [`docs/BLUEPRINT.md`](docs/BLUEPRINT.md) | 产品定位 |
| [`spec/`](spec/) | `.cx` 语言、安全模型、tape 格式 |
| [`facts/prepush-gates.tsv`](facts/prepush-gates.tsv) | 推送前必须通过的全部检查 |
| [`release/`](release/) | 各版本的发布说明与记分板 |

<a id="windows-signing"></a>
## Windows 签名

所有者须为 `release-signing` 环境配置必需的审批人和自定义部署策略，
只允许受保护的发布标签（`v*`），不允许分支。仓库规则集须保护这些标签。
公司签名前检查环境策略和当前标签。签名后的同一份 APE 通过六个平台
原生检查和 Defender 扫描前，发布保持草稿。资格检查不授权发布。

<a id="license"></a>
## 开源许可

采用 [MIT](LICENSE-MIT) 或 [Apache-2.0](LICENSE-APACHE) 双重许可（任选其一）。
