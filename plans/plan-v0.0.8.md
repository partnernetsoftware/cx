# cx.com (逻辑臂) v0.0.8 开发计划

## 1. 版本定位

- 版本号: `v0.0.8`（结构体数组成员嵌套下标写入与 5 文件联合编译打通版）
- 分支与工作树: 分支 `v0.0.8`，工作树 `/home/devali/repos/cx/.claude/worktrees/v0.0.8`
- 产物与映射: `/home/devali/repos/cx/cx.com`（软链接 `/home/devali/.local/bin/cxnn -> /home/devali/repos/cx/cx.com`）

## 2. 本版目标

(1) 版本号推进至 `0.0.8`
- 更新 `VERSION` 为 `0.0.8`，`cxnn --version` 输出 `cx 0.0.8 (logic, 5-target APE)`。

(2) 支持结构体数组成员的嵌套下标写入（`g->locals[i].name[63] = 0;`）
- 在 `parse_stmt` 的 `p->arr[i].field` 分支中，支持后面跟 `[j] = expr` 写入（按 `field_is_cptr` 区分 1/4/8 字节步长）。

(3) 验收标准
- `sh /home/devali/.local/bin/cxnn --version` -> `cx 0.0.8 (logic, 5-target APE)`（`rc=0`）。
- `tests/conform/check-cx-logic.cx` 全量对拍回归全绿（含 `struct-arr-member-nested-idx-write` 用例，`pass=284 fail=0`）。
- 实测 5 文件联合编译 `src/cx_main.cx src/cx_elf64.cx src/cx_macho.cx src/cx_pe64.cx src/cx_codegen_arm64.cx` 100% 编译通过。
- 合入 `main`、打 tag `v0.0.8`、推送 `origin`、同步刷新 `main` 本线路径并清理 `.claude/worktrees/v0.0.8` 工作树。
