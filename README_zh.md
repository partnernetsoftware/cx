[English](README.md) | 中文

<!--
maintenance: keep README.md and README_zh.md in lockstep: same section ids in the same order, same link targets, same table rows; edit both in the same commit.
-->

<a id="what"></a>
# cx

**`partnernetsoftware/cx` 是 `cx` 工具链（`cx.com`）自 `v0.2.0` 基线起的对外产品门面仓、分发中心与精选源码快照仓。**

> **当前状态（Pre-v0.2.0 架构占位）：** 编译器内核孵化（`v0.1.16` / `v0.1.17`）与标准库剥离（`STD-1`..`STD-8` 迁入 `cx-pkgs/std/`）当前仍在 [partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) 与 `partnernetsoftware/cx-pkgs` 推进。待 `check-v01x-exit` 全绿并达到 **`v0.2.0`** 基线后，将以干净的**快照式发布**迁入本仓并切换品牌为 `cx.com`——绝不把内部研发账本、多 Agent 车道锁或历史归档全盘搬入。

<a id="positioning"></a>
## 品牌与仓库定位：为什么不是全盘照搬 `unisacc`？

`cx` 不是把 `unisacc` 改个名字全量复制过来，而是由 [PARTNERNET SOFTWARE](https://partnernetsoftware.com/) 按**“研发母机 — 产品门面 — 库包市场”三仓解耦**打造的新一代原生工具链品牌：

- **单文件、六目标原生直出、零外部工具链：** 单个约 10 MB 的 APE 文件（`cx.com`）既能像脚本一样在内存直接编译运行 `.cx`（热缓存启动约 7 ms），也能直接输出 `{Linux, macOS, Windows} × {x86-64, arm64}` 的零依赖原生 ELF、Mach-O（含签名）与 PE 可执行文件。
- **借鉴 Rust 的模块化与渐进式安全，免去重型工具链负担：** 以 `#pragma cx module / use / dock` 强制模块无环、符号级导入与宿主对接隔离；`v0.2.0` 默认强化运行期句柄与带界检查，`v0.3.0+` 渐进引入模块边界静态所有权子集。
- **三仓各司其职（彻底告别单仓膨胀）：**
  1. **`unisacc`（编译器孵化与重工母机）：** 继续承载自举流水线、NN/tape 模型网表、`opt-ledger` 持续自优化循环以及 1000+ 内部回归批次。
  2. **`cx`（本仓 — 旗舰产品门面与开发者入口）：** 只放面向用户的纯净 `cx.com` 发布资产、精选产品源码快照、统一 `cx` CLI（`run`、`build`、`test`、`pkg`、`fmt`、`check`）、正式语言规范、双语教程示例与公开一致性冒烟测试。
  3. **`cx-pkgs`（统一库包注册中心：`std/` + `pkgs/`）：** 同时托管 `std/`（`v0.1.17` `STD-1`..`STD-8` 迁出的 `sys/mem/stream/text/core` 等核心/闭包内标准库）与 `pkgs/`（37+ 个 L1 官方扩展包，涵盖 TLS 1.3、X.509、HTTP、WebSocket、SMTP、SQLite、TSV 等），由 SHA256 索引与离线 `check-<pkg>.cx` 准入闸门统一治理。

<a id="contents"></a>
## `partnernetsoftware/cx` 仓内放什么、不放什么？

| 维度 | 放进 `partnernetsoftware/cx`（`v0.2.0+`） | 明确不放（留在 `unisacc` 或 `cx-pkgs`） |
|---|---|---|
| **发布产物** | 签名公证版 `cx.com`（`v0.2.0+`）、`SHA256SUMS`、发行说明、单行安装脚本 | `0.2.0` 之前的 `unisacc.com` 历史候选包、`out/b1` 预跑中间产物 |
| **源码形态** | 与每个 `v0.2.x` tag 逐字节对应的精选编译器/驱动/运行库源码快照 | `plans/`、`archive/`、`devsvc` 多窗口锁、`opt-ledger.tsv`、NN 构造草稿 |
| **标准库与扩展包** | 编译期最小内嵌闭包回执与指向 `cx-pkgs/std/` 的版本锁定清单 | `std/*` 与 `pkgs/*` 库包源码、`index.tsv` 及逐包 `check-*.cx`（全部归 `cx-pkgs`） |
| **开发者体验** | 统一 `cx` CLI（`run/build/test/pkg`）、`cx.toml`/`cx.lock` 规范、`docs/`、`examples/` | 内部发版链与舰队运维工具（`prerun-run`、`chain-verdict`、`bg-candidate`、`procguard`） |
| **测试集** | 轻量快速的语言一致性与六目标公开冒烟测试（`tests/conform/`） | `unisacc` 内 1085+ 个自举、变异与内部回归批次 |

<a id="docs"></a>
## 架构与产品化蓝图文档

关于 `partnernetsoftware/cx` 的目录结构设计、从 `unisacc` 快照式发布的四项前置契约、产品品牌塑造（对标 Rust / Node.js / QuickJS / Python）以及 `cx-pkgs`（`std/` + `pkgs/`）如何重构自有产业链，详见双语蓝图：

- **中文规划蓝图：** [docs/BLUEPRINT_zh.md](docs/BLUEPRINT_zh.md)
- **English Blueprint:** [docs/BLUEPRINT.md](docs/BLUEPRINT.md)
