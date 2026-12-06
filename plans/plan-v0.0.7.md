# cx.com (逻辑臂) v0.0.7 开发计划

## 1. 版本定位

- 版本号: `v0.0.7`（结构体中内联结构体数组成员访问与多文件自编译推进版）
- 分支与工作树: 分支 `v0.0.7`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.7`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.7`
- 更新 `VERSION` 为 `0.0.7`，`cxnn --version` 输出 `cx 0.0.7 (logic, 5-target APE)`。

(2) 支持结构体中内联结构体数组字段成员读取（`g->locals[i].name`）
- 扩展 `parse_primary` 中 `p->arr[i].field` / `s.arr[i].field` 读取逻辑，除结构体指针字段（`field_psid`）外同步支持内联结构体数组字段（`field_sid >= 0`）。

(3) 验收标准
- `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.7 (logic, 5-target APE)`（`rc=0`）。
- `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（含 `struct-inline-struct-arr-member` 用例，`pass=283 fail=0`）。
- 合入 `main`、打 tag `v0.0.7`、推送 `origin`、同步刷新 `main` 本线路径并清理 `.claude/worktrees/v0.0.7` 工作树。
