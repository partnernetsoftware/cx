[英文](README.md) | 中文

<!--
维护：README.md 与 README_zh.md 保持相同的章节 ID、顺序、链接目标和表格行；在同一提交中更新。
-->

<a id="what"></a>
# cx

**`partnernetsoftware/cx` 是 `cx` 的源码和分发仓库。`cx` 是单文件原生 C99 与 `.cx` 工具链。**

源码版本：[`v0.5.101`](VERSION)。变更和已知问题见[发布说明](release/notes-v0.5.101.md)，已公开的下载见 [GitHub Releases](https://github.com/partnernetsoftware/cx/releases)。

用 `cx run examples/hello.cx a b` 运行，`cx build examples/hello.cx -o hello`
构建，或 `cx check examples/hello.cx` 检查。`cx test [PATH]` 无参运行以
`_test.cx` 或 `_test.c` 结尾的文件（默认目录 `tests/`）。用 `cx help` 查看用法。

<a id="positioning"></a>
## 品牌与三仓解耦定位

`cx` 是由 [PARTNERNET SOFTWARE](https://partnernetsoftware.com/) 自研的面向 `{Linux, macOS, Windows} × {x86_64, arm64}` 六目标的单文件原生 C99/`.cx` 工具链与脚本运行器：

- **单个 ~10 MB 文件、六目标原生直出、零外部工具链：** `cx.com` 支持内存直接编译运行 `.cx`（热缓存启动约 7 ms），也可免外部链接器直出内置 C99/POSIX 库的 ELF、Mach-O 与 PE 原生可执行文件。
- **借鉴 Rust 的模块化与渐进式安全，免除重型工具链负担：** 以 `#pragma cx module / use / dock` 强制无环模块、符号级导入与宿主对接隔离；`v0.2.0` 默认开启运行期句柄与带界检查，`v0.3.0+` 渐进引入 `CXIF` 模块边界静态所有权契约。
- **三仓解耦架构（告别单仓膨胀）：**
  1. **[partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc)（编译器重工母机）：** 承载自举流水线、NN/tape 模型网表、`opt-ledger` 自优化循环与 1000+ 内部验证批次。
  2. **`partnernetsoftware/cx`（本仓 — 旗舰产品门面）：** 承载签名版 `cx.com` 发行包、统一 `cx` CLI（`run`、`build`、`test`、`pkg`、`check`、`self-update`）、纯净源码快照、正式 `.cx` 语言规范、双语文档与可运行示例。
  3. **`partnernetsoftware/cx-pkgs`（统一库包中心）：** 统一托管 `std/`（由 [`std.lock.tsv`](std.lock.tsv) 精确锁定编入 `cx.com` 的核心标准库）与 `pkgs/`（37+ 个 SHA256 锁定且离线自证的 L1 官方扩展包）。

<a id="layout"></a>
## 仓库雏形目录结构

| 路径 | 职责说明 | v0.2.0 发布前状态 |
|---|---|---|
| [`install.sh`](install.sh) / [`install.ps1`](install.ps1) | 跨平台单行安装脚本（强制核验 `SHA256SUMS`） | 已就绪（`v0.2.0` 发布前友好提示并指向过渡源） |
| [`std.lock.tsv`](std.lock.tsv) | 外部 `cx-pkgs` 仓的唯一提交钉选 | 默认 `~/repos/cx-pkgs`，也可设 `CX_PKGS`；开发门拒绝脏工作树和不同提交 |
| [`cli/`](cli/) / [`compiler/`](compiler/) / [`include/`](include/) / [`spec/`](spec/) | 统一 CLI 前端、脱敏编译器/编码器快照、内置头与正式语言规范槽位 | 目录边界与准入红线已定义 |
| [`examples/`](examples/) / [`tests/conform/`](tests/conform/) | 开箱即跑示例（`hello.cx`、`cx.toml.example`）与 `<30s` 公开冒烟测试集 | 示例与测试范围已就绪 |
| [`release/`](release/) | 历次 `v0.2.x` 发行说明、`SHA256SUMS` 与可复现核验回执 | 已就绪 |

<a id="docs"></a>
## 核心规划与交接文档索引

- **产品定位与生态架构蓝图：** [中文 (`docs/BLUEPRINT_zh.md`)](docs/BLUEPRINT_zh.md) · [English (`docs/BLUEPRINT.md`)](docs/BLUEPRINT.md)
- **GCC 与 Clang 的 CX 宿主驱动：** [English (`docs/HOST-DRIVERS.md`)](docs/HOST-DRIVERS.md) · [中文 (`docs/HOST-DRIVERS_zh.md`)](docs/HOST-DRIVERS_zh.md)
- **`cx` CLI 与 `cx.toml` / `cx.lock` 规范：** [中文 (`docs/CLI-AND-PKG-SPEC_zh.md`)](docs/CLI-AND-PKG-SPEC_zh.md) · [English (`docs/CLI-AND-PKG-SPEC.md`)](docs/CLI-AND-PKG-SPEC.md)
- **`v0.2.0` 品牌切换与迁仓交接核对单：** [中文 (`docs/CUTOVER-CHECKLIST_zh.md`)](docs/CUTOVER-CHECKLIST_zh.md) · [English (`docs/CUTOVER-CHECKLIST.md`)](docs/CUTOVER-CHECKLIST.md)

<a id="license"></a>
## 开源许可

采用 [MIT](LICENSE-MIT) 或 [Apache-2.0](LICENSE-APACHE) 双重许可（任选其一）。
