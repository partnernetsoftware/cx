# `cx` 产品门面仓定位与生态架构蓝图（`v0.2.0` 基准）

[English](BLUEPRINT.md) | [返回主页 README](../README_zh.md)

> **背景口径（2026-12-01）：** 当前 AI Agent 研发舰队正在 [partnernetsoftware/unisacc](https://github.com/partnernetsoftware/unisacc) 推进 `v0.1.16` / `v0.1.17`，并将核心标准库（`STD-1`..`STD-8`）与扩展库包统一迁往 `partnernetsoftware/cx-pkgs`（`std/` 与 `pkgs/`）。本文档重点回答两个核心问题：**既然库包都在 `cx-pkgs` 里，未来的 `partnernetsoftware/cx` 仓到底装什么？它是把 `unisacc v0.2.0` 全盘搬过来，还是打造成一个怎样的独立产品品牌？**

---

## 1. 核心架构裁断：全盘迁移 `unisacc`，还是打造“纯净产品门面仓”？

**明确结论：绝不把 `unisacc` 全盘照搬过来，而是采用“研发母机 — 产品门面 — 库包中心”三仓解耦架构，`partnernetsoftware/cx` 只做面向用户与生态的纯净产品门面仓（Storefront & Distribution Hub）。**

原因非常直接：
1. **库包已经剥离：** `v0.1.17` 完成后，`std/`（`sys`、`mem`、`stream`、`text`、`core` 及闭包内包）和 `pkgs/`（37+ 个 L1 标准扩展包）都已在 `cx-pkgs` 安家。
2. **研发母机极重：** `unisacc` 里沉淀着 42 张模型状态网表、1085+ 个内部回归与变异测试批次、`devsvc` 多窗口并发锁、`opt-ledger.tsv` 持续自优化账本以及历次演进归档。这些是你们打造编译器的“重型机床”，但对使用 `cx` 写业务和工具的开发者来说全是认知噪音。

因此，自 `v0.2.0` 起的理想格局是**三仓各司其职**（与 `unisacc/plans/version-roadmap.md` 中“对外门面迁到独立新仓、快照式定期发布”的方向完全咬合）：

| 支柱角色 | 对应代码仓 | 业界对标心智 | 核心职责边界 |
|---|---|---|---|
| **1. 编译器重工母机（Foundry）** | `partnernetsoftware/unisacc` | 内部孵化实验室与自举机床 | 承载 g1/g2/g3 自举链、NN/tape 模型网表、`v0.2.x` asm 热切片与权重自优化循环（`opt-ledger`）、`devsvc` 多 Agent 协同基础设施及 1000+ 内部严苛验证批次。 |
| **2. 旗舰产品门面（Storefront）** | **`partnernetsoftware/cx`** | `rust-lang/rust` 门面 + `deno`/`bun` 极简体验 | **自 `v0.2.0` 起按版本接收纯净快照发布：** 签名版单文件 `cx.com`、统一 `cx` CLI 外壳（`run/build/test/pkg/fmt/check`）、脱敏净化后的编译器/运行库源码快照、正式语言规范、双语上手文档、精选示例与公开一致性冒烟测试。 |
| **3. 统一库包中心（Library Home）** | **`partnernetsoftware/cx-pkgs`** | 官方 `std` + 严选版 `crates.io` | 同时托管 **`std/`**（`STD-1`..`STD-8` 核心标准库，编译发布时按锁定哈希编入 `cx.com`）与 **`pkgs/`**（L1 官方标准扩展包 + L2 垂直领域包），由 `index.tsv` SHA256 锁定、`.tlib` 预编译缓存与离线 `check-<pkg>.cx` 准入闸治理。 |

---

## 2. `partnernetsoftware/cx` 仓内具体装什么？（目录与边界设计）

既然 `std/` 与 `pkgs/` 在 `cx-pkgs`，重型研发基建留在 `unisacc`，未来的 `partnernetsoftware/cx` 将保持极度克制、干净、一眼看懂：

```text
partnernetsoftware/cx/
├── README.md / README_zh.md       # 60 秒看懂产品定位、单行安装命令、3 段立即可跑的代码示例
├── LICENSE                        # 面向公开工具链的清晰许可证声明
├── install.sh / install.ps1       # 零依赖安装脚本（自动拉取对应版本 cx.com 并校验 SHA256 与签名）
├── std.lock.tsv                   # 当前版本 cx.com 内嵌绑定的 cx-pkgs/std/ 精确 commit OID 与逐文件 SHA256 清单
├── cli/                           # 产品化 CLI 入口层：cx run | build | test | pkg | fmt | check | self-update
├── compiler/                      # 经脱敏净化的编译器、驱动、六平台编码器（ELF/Mach-O/PE）与 tape 运行时源码快照
├── include/                       # 极简隐式前导 cx.h 与随行的内置 C99/POSIX 头文件
├── spec/                          # 正式版 .cx 语言规范（#pragma cx module/use/dock、ABI 约定、运行期/静态安全语义）
├── docs/                          # 双语开发者文档：5 分钟上手、C99 迁 .cx 指南、CLI 手册、cx.toml 与包管理规范
├── examples/                      # 开箱即跑的单文件与多模块示例（HTTPS 客户端、SQLite 读写、CLI 工具、六平台交叉编译）
├── tests/conform/                 # 面向外部验证的快速语言一致性与六目标冒烟测试集（30 秒内跑完）
└── release/                       # 历次 v0.2.x 发行说明、SHA256SUMS 与可复现构建核验回执
```

### 切仓前必须落锤的四项工程契约

1. **内容边界契约（放什么 / 拦什么）：** 只放上述产品面目录；严禁任何 `plans/`、`archive/`、`out/`、`waivers-*.tsv`、`devsvc` 锁文件或内部 Agent 调度脚本流入 `partnernetsoftware/cx`。
2. **快照式发布流水线（怎么从母机推过来）：** 直接复用 `unisacc` 成熟的 `release-exec` 七步发布链，把目标仓库参数化（`--target-repo partnernetsoftware/cx`）。每次 `v0.2.x` 在母机过完六目标 CI 与出口门后，一键导出路径脱敏的纯净源码树 + 签名版 `cx.com` 到本仓，不人工拷文件。
3. **版本号与标准库锁单一真源：** `cx.com v0.2.x` 的版本标签与仓内 `std.lock.tsv` 严格一一绑定，任何人都可以通过公开的 `cx` 源码快照 + 对应的 `cx-pkgs/std/` OID 独立复现对拍。
4. **品牌字符串与兼容过渡期：** 本仓公开源码只出现 `#pragma cx` 新拼写；`cx --version`、帮助面板、报错文案统一输出 `cx` 与 `partnernetsoftware/cx`，底层在 `v0.2.x` 周期内静默兼容旧 `UNISACC_*` 环境变量，确保内部舰队零震荡切换。

---

## 3. 产品品牌塑造：把 `cx` 做成什么样的品牌？

如果说 `unisacc` 的气质是“硬核编译器实验室”，那么 **`cx` 的产品品牌心智应当非常锋利**：

> **`cx` —— 面向系统工程与 AI Agent 时代的单文件零依赖原生语言工具链**
> *One 10 MB file · Script in 7 ms · Ship to 6 native targets · C99 performance with Rust-inspired module discipline.*

### 3.1 对标主流产品的差异化身位

| 维度 | `cx` (`cx.com v0.2.0`) | Rust | Node.js / Bun | QuickJS | Python |
|---|---|---|---|---|---|
| **品牌一句话心智** | “像写脚本一样快，像发单文件 C/Rust 一样稳，10 MB 装完整个世界” | 工业级编译期安全系统语言，但工具链与心智负担重 | 全栈动态脚本运行时，依赖树庞大 | 极致小巧的嵌入式 JS 解释器 | 通用胶水与数据科学解释器 |
| **安装与分发形态** | **单个 `cx.com` 文件（约 10 MB）**，自带 libc 与六平台编码器 | `rustup` + `cargo` + LLVM + 平台链接器（数百 MB 起） | 运行时二进制 + `node_modules` | ~1 MB 解释器二进制 | 解释器 + `venv` / `pip` / 系统动态库 |
| **运行与构建体感** | 热缓存直跑 **~7 ms**；`cx build` 免链接器直出 6 平台零依赖二进制 | 运行极快，无原生脚本直跑，冷编译慢 | 冷启 20–80 ms；单文件打包需塞入整套运行时 | 冷启 ~2 ms，解释执行无原生机器码性能 | 冷启 20–50 ms，解释执行慢，跨机打包脆弱 |
| **模块化与安全演进** | `#pragma cx` 无环模块；`v0.2` 默认运行期句柄/带界检查 → `v0.3` 静态所有权子集 | 编译期借用检查 + Cargo crate（静态安全天花板） | GC 内存安全；ESM/CJS 历史包袱 | GC 内存安全；调系统底层仍需手写 C 绑定 | GC 内存安全；动态弱类型，C 扩展易破界 |
| **AI Agent 生产力** | 零歧义 C99 函数体 + SHA256 锁定包表 + 强制离线 `check-*.cx` 自检 | 报错清晰，但复杂生命周期常让 Agent 陷入多轮编译死循环 | 生态极大，但传递依赖升级与环境漂移频发 | 缺少官方密码学/TLS/HTTP/SQLite 标准库 | 写原型极快，但上生产与跨平台复现成本高 |

### 3.2 让品牌立住的三大产品化抓手（`v0.2.0` 必做体验升级）

1. **现代子命令外壳（告别 `--` 陷阱）：**
   将 `sh ./unisacc.com a.cx -- args` 升级为直觉化的 `cx run a.cx args`、`cx build a.cx -o app --target win/x86_64`、`cx test`、`cx pkg add http.httpc`、`cx check`。再也不会因为漏写 `--` 把业务参数当成编译器参数导致 7 ms 缓存失效或误写文件。
2. **零软链包管理（`cx.toml` + `cx.lock`）：**
   彻底隐藏“手工 `ln -s` 建目录软链 + 手写 `cxroot.tsv`”的内部机制。用户在任何目录执行 `cx init` 或 `cx pkg add`，`cx` 自动从 `cx-pkgs` 拉取包至全局缓存 `~/.cache/cx/pkgs`、校验 SHA256 并在底层自动组装模块根表。
3. **单文件独立脚本即写即跑：**
   哪怕不在任何工程目录下，写一个单文件 `hello_https.cx`，`cx run` 也能直接解析内嵌的 `std.*` 和本机已缓存的 `cx-pkgs` L1 包，做到比 Python 脚本更省心（连 `venv` 都不用建）。

---

## 4. `cx-pkgs`（`std/` + `pkgs/`）在双仓体系中的核心作用

随着 `v0.1.17` 把 `std/` 迁入，`cx-pkgs` 成为整个 `.cx` 生态真正的**“标准库与供应链心脏”**：

1. **`std/` 层（内嵌与核心底座）：**
   收纳 `std/sys`、`std/mem`、`std/stream`、`std/text`、`std/core` 及经核实的闭包内模块。全生态只有 `std/` 里的 L0 宿主对接单元允许写 `#pragma cx dock`。每次构建发布 `cx.com` 时按 `std.lock.tsv` 精确打包进去，既保证 `cx.com` 单文件开箱即用，又让标准库演进在 `cx-pkgs` 里独立可测、字节可对拍。
2. **`pkgs/` 层（L1 官方标准扩展包 + L2 垂直生态包）：**
   - **37 个 L1 包已就位：** `crypto.*`（16 个：TLS 1.3、X.509、RSA-4096、P-256、X25519、AES-GCM、ChaCha20-Poly1305、SHA-256/384/512）、`http.*`（8 个）、`mail.smtp`、`net.ws`、`sqlite.db`、`tsvx.*`（3 个）、`proc.*`（2 个）、`argx.args`、`sec.redact`、`workspace.cxrootwalk`、`fmt.numfmt`、`log.errormon`，加上 `v0.1.17` 即将落库的 `net.httpd` 与 `textx`，常用服务端与工具链积木已基本齐备。
   - **三条铁律守住质量：** 强制离线 `check-<pkg>.cx` 零失败、严禁裸 `#include`/libc 直调（天然跨六平台）、`index.tsv` 精确 SHA256 登记。
   - **`.tlib` 预编译提速：** 配合内容寻址的 `.tlib` 磁带库缓存，十几个单元的 TLS + HTTP 栈无需每次重编源码，亚秒级完成链接。
   - **公私分层支撑商业闭环：** `std/` 与通用 L1 `pkgs/` 随 `cx v0.2.0` 开源以建立技术品牌；涉及公司核心机密的 FinTech 实盘接口、量化因子库与内部舰队治理模块放入私有 L2 索引（如 `pn.*`），同一套 `cx pkg` 工具链无缝打通。

---

## 5. 重构 PartnerNet Software 自有产业链的三层闭环

当 `cx`（产品门面）+ `cx-pkgs`（标准与扩展库包）成型后，[PARTNERNET SOFTWARE](https://partnernetsoftware.com/) 的两条业务线将跑在同一套完全自主可控的底座上：

1. **内部运维与多 Agent 舰队基建（彻底去外部运行时）：** 全面替代服务器与工作站里零散的 Python、Node、curl 脚本（如纯 `.cx` 邮件告警、安全巡检、SQLite 账本、仓库审计），实现单文件零漂移运维。
2. **AI Agent 旗舰产品线（[MiniCon](https://github.com/partnernetsoftware/minicon) & AgenTerm）：** MiniCon 凭借 660 KB 单文件终端 + `--control` 接口服务人类与 Agent；`cx.com` 则作为 MiniCon 家族与 AgenTerm 的原生插件、自动化脚本与 MCP 侧车引擎，提供 7 ms 热启动与 L0/L1 严格权限隔离。
3. **自营 FinTech 与量化研发管线：** 行情抓取（WebSocket/HTTPS）、TSV/列式数据清洗、回测审计闸门与风控旁路全部跑在 `.cx` 上——既有 C99 零 GC 抖动的确定性延迟，又有现代包管理与 SHA256 供应链审计能力。

---

## 6. 三阶段演进与切仓路线图

| 阶段 | 里程碑节点 | `unisacc`（重工母机） | `cx-pkgs`（库包中心） | `partnernetsoftware/cx`（产品门面） |
|---|---|---|---|---|
| **第一阶段：剥离与蓄力** | `v0.1.16` – `v0.1.17` | 过 `check-v01x-exit` 出口门；完成 `STD-1`..`STD-8`、`net.httpd`、`textx` 迁出与 L0/L1 字节盘点 | 落定 `std/` 镜像与锁定表，扩充 `pkgs/` L1 包，保持六目标离线检查全绿 | **当前阶段（规划占位）：** 承载中英双语产品定位与架构蓝图，对现有 Agent 研发窗口零干扰 |
| **第二阶段：品牌切换与首发** | **`cx.com v0.2.0`** | 完成 `v0.2.0` NN/tape 目标；用参数化 `release-exec` 导出首份脱敏源码快照与 `cx.com` | 发布与 `cx v0.2.0` 对齐的公开版 `std/` + L1 `pkgs/` 索引；启用 `.tlib` 包缓存 | **正式开张：** 落入首份纯净产品快照、签名版 `cx.com v0.2.0`、`cx run/build/test/pkg` 子命令与 `cx.toml`，仓库转为公开 |
| **第三阶段：生态与产业闭环** | `cx v0.2.x` – `v0.3.0+` | 持续推进 asm 热切片与权重自优化循环，按版本向 `cx` 仓投送稳定快照 | 上线包索引门户站与多源注册表（公开 L1 + 私有 `pn.*` L2） | `v0.3.0` 引入模块边界静态所有权子集；与 MiniCon / AgenTerm 1.0 深度捆绑形成完整产品矩阵 |
