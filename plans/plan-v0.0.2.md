# cx.com (逻辑臂) v0.0.2 开发计划

## 1. 版本定位

- 版本号: `v0.0.2`（`unisacc` 核心日常工具链打通版）
- 分支与工作树: 分支 `v0.0.2`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.2`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.2`
- 更新 `VERSION` 为 `0.0.2`，`cxnn --version` 输出 `cx 0.0.2 (logic, 5-target APE)`。

(2) 打通 `unisacc/tools/status.cx`
- 按需注入零 libc `strcspn`、`fputs`、`usleep`、`execl`。
- 实测 `sh /home/devali/.local/bin/cxnn tools/status.cx` 在 `/home/devali/repos/unisacc` 下精确 `rc=0`。

(3) 推进 `unisacc/tools/chain-ready.cx`
- 支持全局数组初始化中的浮点字面量（如 `300.5`）。
- 实测 `sh /home/devali/.local/bin/cxnn tools/chain-ready.cx` 编译链接并运行。

(4) 修复零 libc `printf` 多修饰符格式（`%llu`/`%lld`/`%llx`）
- 消除 `std/sys/tests/check-hostabi.cx` 等程序输出 `4096u` 多余尾字符问题。

## 3. 验收标准

(1) `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.2 (logic, 5-target APE)`（`rc=0`）。
(2) `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（`fail=0`）。
(3) `unisacc/tools/status.cx` 经 `cxnn` 实跑 `rc=0`。
(4) `std/sys/tests/check-hostabi.cx` 经 `cxnn` 实跑 `rc=0` 且无多余 `u` 尾字符。
(5) 合入 `main`、打 tag `v0.0.2`、推送 `origin` 并清理 `.claude/worktrees/v0.0.2` 工作树。
