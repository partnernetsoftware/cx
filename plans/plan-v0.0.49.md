# v0.0.49 动态规划

## 目标
- 将 `MAX_LOCALS` 从 `256` 扩至 `1024`、`MAX_GLOBALS` 从 `1024` 扩至 `2048`，支持超大型单函数（如 `unisacc/tools/chain-ready.cx` 1000+ 行 `main()`）。
- 新增第 324 项验收用例 `many-locals-300`，保持 324/324 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.49 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=324 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
