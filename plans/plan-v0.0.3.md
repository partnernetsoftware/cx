# cx.com (逻辑臂) v0.0.3 开发计划

## 1. 版本定位

- 版本号: `v0.0.3`（完整 SSE2 浮点算术版）
- 分支与工作树: 分支 `v0.0.3`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.3`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.3`
- 更新 `VERSION` 为 `0.0.3`，`cxnn --version` 输出 `cx 0.0.3 (logic, 5-target APE)`。

(2) 完整 SSE2 64 位 `double` 浮点算术与比较
- 浮点字面量（`3.14`, `0.5`, `1.5e2`）解析为精确 IEEE 754 `double` 64 位位模式。
- `LocalInfo.is_dbl` 与 `Cg.last_is_dbl` 跟踪浮点表达式类型。
- SSE2 算术与比较: `addsd` (`+`), `subsd` (`-`), `mulsd` (`*`), `divsd` (`/`), `ucomisd` (`<`, `<=`, `>`, `>=`)，以及 `(int)d` / `(long)d` 截断转换 `cvttsd2si`。

(3) 验收标准
- `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.3 (logic, 5-target APE)`（`rc=0`）。
- `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（含 SSE2 浮点算术、浮点字面量、浮点比较与 `(int)d` 转换用例，`pass=280+ fail=0`）。
- 合入 `main`、打 tag `v0.0.3`、推送 `origin` 并清理 `.claude/worktrees/v0.0.3` 工作树。
