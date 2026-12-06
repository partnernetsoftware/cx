# cx.com (逻辑臂) v0.0.5 开发计划

## 1. 版本定位

- 版本号: `v0.0.5`（多目标后端对齐版）
- 分支与工作树: 分支 `v0.0.5`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.5`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.5`
- 更新 `VERSION` 为 `0.0.5`，`cxnn --version` 输出 `cx 0.0.5 (logic, 5-target APE)`。

(2) 扩展 ARM64 纯逻辑后端（`src/cx_codegen_arm64.cx`）
- 补齐多函数调用、局部标量变量、算术/比较与控制流（`if`/`else`/`while`）的原生 AArch64 指令发射。
- 实测 `-b lnx/arm64` 与 `-b osx/arm64` 生成合法的 ELF64 AArch64 与 Mach-O ARM64 二进制，并在 `tests/conform/check-cx-logic.cx` 增加跨目标对拍验证项。

(3) 验收标准
- `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.5 (logic, 5-target APE)`（`rc=0`）。
- `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（含 ARM64 多函数/局部变量/控制流跨目标生成校验，`pass=282+ fail=0`）。
- 合入 `main`、打 tag `v0.0.5`、推送 `origin`、同步刷新 `main` 本线路径并清理 `.claude/worktrees/v0.0.5` 工作树。
