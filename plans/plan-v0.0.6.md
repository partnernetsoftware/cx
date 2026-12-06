# cx.com (逻辑臂) v0.0.6 开发计划

## 1. 版本定位

- 版本号: `v0.0.6`（零 libc `stdio` 补全与多文件自编译推进版）
- 分支与工作树: 分支 `v0.0.6`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.6`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.6`
- 更新 `VERSION` 为 `0.0.6`，`cxnn --version` 输出 `cx 0.0.6 (logic, 5-target APE)`。

(2) 补齐零 libc `fseek` / `ftell` / `ferror`
- 基于 Linux x86_64 `lseek` 系统调用按需注入 `fseek`/`ftell`/`ferror`，清零 `src/cx_main.cx` 全部 `stdio` 符号依赖。

(3) 验收标准
- `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.6 (logic, 5-target APE)`（`rc=0`）。
- `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（含 `fseek`/`ftell`/`ferror` 实测用例，`pass=282 fail=0`）。
- 合入 `main`、打 tag `v0.0.6`、推送 `origin`、同步刷新 `main` 本线路径并清理 `.claude/worktrees/v0.0.6` 工作树。
