# v0.0.43 动态规划

## 目标
- 修复顶层全局变量预扫描未跳过 `*const` / `*volatile` 限定符（如 `static const char *const cr_gate_names[] = { ... };`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 318 项验收用例 `global-const-char-ptr-const-arr`，保持 318/318 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.43 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=318 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
