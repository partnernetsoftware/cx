# v0.0.44 动态规划

## 目标
- 将函数式宏体缓冲 `CxFnMacro.body` 从 `2048` 字节扩至 `16384` 字节（`bi < 16382`），避免大型 X-macro（如 `chain-ready.cx` 的 `CR_GATE_ROSTER(X)`）被截断。
- 新增第 319 项验收用例 `xmacro-large-body-4kb`，保持 319/319 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.44 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=319 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
