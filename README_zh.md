[English](README.md) | 中文

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
-->

<a id="what"></a>
# cx

**`partnernetsoftware/cx` 是 `cx` 工具链（`cx.com`）自 `v0.2.0` 基线起的对外产品门面仓、分发中心与精选源码快照仓。**

> **当前状态（Pre-v0.2.0 产品雏形已就绪）：** 编译器内核孵化（`v0.1.16` / `v0.1.17`）与标准库剥离（`STD-1`..`STD-8` 迁入 `cx-pkgs/std/`）当前正在 [partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) 与 `partnernetsoftware/cx-pkgs` 推进。本仓已搭好完整的目录骨架、CLI/包管理契约与迁仓核对单；待上游 `check-v01x-exit` 全绿并达到 **`v0.2.0`** 基线后，将通过自动化快照导出正式落仓并切换品牌为 `cx.com`。

<a id="products"></a>
## 双产品形态：`cx-lgc.com` 与 `cx-nn.com`

自 `v0.5.95` 迁移线起，本仓并列托管两个单文件 APE 编译器产品：

| 产品 | 分支臂 | 构造入口 | 源码目录 | 说明 |
|---|---|---|---|---|
| `cx-lgc.com` | 逻辑臂 | [`tools/build-cx-ape.cx`](tools/build-cx-ape.cx) | `src/`、`compiler/` | 五目标自举 C99/`.cx` 编译器（`gen2 == gen3` 不动点）；为原 `cx.com` 的字节等价改名 |
| `cx-nn.com` | NN 臂 | `tools/build-cx-nn.cx` | `nn/` | 自 `unisacc` 冻结点 `00a32678` 迁入的神经网络/表驱动编译器臂；首期通过 [`cx-nn.yml`](.github/workflows/cx-nn.yml) 在 `lnx/x86_64` 上构造并验证 |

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

| 路径 | 职责说明 | Pre-v0.2.0 当前就绪状态 |
|---|---|---|
| [`install.sh`](install.sh) / [`install.ps1`](install.ps1) | 跨平台单行安装脚本（强制核验 `SHA256SUMS`） | 已就绪（`v0.2.0` 发布前友好提示并指向过渡源） |
| [`std.lock.tsv`](std.lock.tsv) | `cx.com` 内嵌绑定的 `cx-pkgs/std/` 提交 OID 与逐模块 SHA-256 锁表 | 表头契约已就绪，供 `v0.2.0` 导出器自动填充 |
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
