# `unisacc` → `partnernetsoftware/cx`（`v0.2.0`）品牌切换与迁仓交接清单

[English](CUTOVER-CHECKLIST.md) | [架构蓝图](BLUEPRINT_zh.md) | [CLI 与包管理规范](CLI-AND-PKG-SPEC_zh.md)

> **适用对象：** 供项目所有者及 AI Agent 研发舰队（`cc`、`cdx*`、`agy*`、`fable*`）在 `partnernetsoftware/unisacc` 完成 `v0.1.16` / `v0.1.17` 并达到 **`v0.2.0`** 基线时，按单逐项核销并执行正式迁仓。

---

## 第一关：上游母机与库包就绪门禁（`unisacc` & `cx-pkgs`）

- [ ] **`v0.1.x` 出口门全绿：** `check-v01x-exit` 在 `{lnx, osx, win} × {x86_64, arm64}` 六目标实跑全绿，`cxsa_valid == 0`，分支收敛。
- [ ] **`cx-pkgs/std/` 标准库剥离闭环（`STD-1`..`STD-8`）：** `std/sys`、`std/mem`、`std/stream`、`std/text`、`std/core` 及经核实的闭包内模块已在 `partnernetsoftware/cx-pkgs` 逐字节对齐落库，离线 `check-*.cx` 全绿，且生成对应的 `std.lock.tsv` 锁定清单。
- [ ] **`cx-pkgs/pkgs/` L1 扩展包基线就绪：** 现有 37+ 个 L1 包及 `v0.1.17` 迁入的 `net.httpd`、`textx` 全部通过 `tools/verify-index.cx`，L1 包内零违规 `#pragma cx dock`。
- [ ] **Windows L0 体验补齐：** Windows 端文件系统/进程路径已完成 UTF-8 ↔ UTF-16（`*W` 系列接口）改造并通过非 ASCII 路径实测；`sy_poll` 与 `deadline` 就绪等待按 `std-surface.tsv` 补齐验证。
- [ ] **`v0.2.0` 候选产物达标：** `unisacc` 侧 `v0.2.0` 退出判据实测全绿并通过六目标 CI。

---

## 第二关：产品外壳与品牌净化门禁（`cx.com v0.2.0`）

- [ ] **统一子命令入口就位：** `cx run`、`cx build`、`cx test`、`cx check`、`cx pkg`、`cx self-update` 在 `cx.com` 内置生效，同时向后兼容传统驱动参数。
- [ ] **品牌术语与报错全面净化：**
  - 公开文档与示例唯一使用 `#pragma cx` 拼写。
  - 用户可见报错文案从 `unisa pragma` 统一更新为 `cx pragma`。
  - `cx --version` 输出 `cx 0.2.0`。
  - 环境变量优先读取 `CX_*`，并在 `v0.2.x` 过渡期内兼容读取 `UNISACC_*`。
- [ ] **企业级代码签名与公证：** 对齐 `minicon` 的 `CODE_SIGNING_POLICY.md`，以 **PARTNERNET SOFTWARE PTY LTD** 身份完成 macOS 签名公证与 Windows PE Authenticode 签名。

---

## 第三关：自动化纯净快照导出（`unisacc` → `partnernetsoftware/cx`）

- [ ] **参数化发布导出器（`release-exec --target-repo partnernetsoftware/cx`）：**
  - 自动填充本仓预留槽位：`cli/`、`compiler/`、`include/`、`spec/`、`std.lock.tsv`、`tests/conform/` 与 `release/notes-v0.2.0.md`。
  - 强制经过 `scrub-home-paths` 脱敏，确保导出树中零本机路径、零内部 Agent 窗口标识、零私有地址残留。
  - 强拦截黑名单：**严禁** `plans/`、`archive/`、`out/`、`opt-ledger.tsv`、`waivers-*.tsv` 或 `devsvc` 状态文件进入本仓。
- [ ] **独立复现对拍通过：** 仅凭本仓导出的公开源码快照 + `std.lock.tsv` 锁定的 `cx-pkgs/std/` 提交，可独立验证构建回执一致性。
- [ ] **公开一致性冒烟全绿：** `cx test tests/conform` 在 Linux / macOS / Windows 上 30 秒内零失败跑完。

---

## 第四关：正式公开上线顺序

1. 先核查 `partnernetsoftware/cx-pkgs` 中无任何内部专有业务代码（专有包独立于私有 `pn.*` 仓库），将 `cx-pkgs` 切换为 **Public**。
2. 运行快照导出器将 `v0.2.0` 推入 `partnernetsoftware/cx`，打上 `v0.2.0` 标签并在 Releases 上传签名版 `cx.com` 与 `SHA256SUMS`。
3. 在干净的 Linux、macOS、Windows 机器上实测 `install.sh` 与 `install.ps1` 一键安装与 `cx run examples/hello.cx`。
4. 将 `partnernetsoftware/cx` 仓库切换为 **Public**，并更新 [PartnerNet Software 官网](https://partnernetsoftware.com/) 产品链接。
5. 在 `partnernetsoftware/unisacc` 顶部加入醒目说明：引导用户前往 `partnernetsoftware/cx` 获取 `v0.2.0+` 正式版，`unisacc` 继续作为编译器底层孵化母机运行。
