# v0.0.52 动态规划

## 目标
- 支持顶层全局多变量逗号声明中混合标量与数组（如 `static int nr, ord[MAXR];`），推进 `unisacc/tools/derive.cx` 实跑编译。
- 新增第 327 项验收用例 `global-multi-decl-scalar-and-arr`，保持 327/327 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.52 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=327 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
