# cx.com (逻辑臂) v0.0.4 开发计划

## 1. 版本定位

- 版本号: `v0.0.4`（纯逻辑臂自举推进版）
- 分支与工作树: 分支 `v0.0.4`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.4`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.4`
- 更新 `VERSION` 为 `0.0.4`，`cxnn --version` 输出 `cx 0.0.4 (logic, 5-target APE)`。

(2) 攻克纯逻辑臂自举关键语法缺口
- 支持全局标量指针下标写入（`g_planbuf[g_plann] = 0;`）及自编译 `src/cx_main.cx` 过程中暴露的后续语法/符号缺口。

(3) 验收标准
- `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.4 (logic, 5-target APE)`（`rc=0`）。
- `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（`pass=281+ fail=0`）。
- 合入 `main`、打 tag `v0.0.4`、推送 `origin` 并清理 `.claude/worktrees/v0.0.4` 工作树。
