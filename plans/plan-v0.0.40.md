# v0.0.40 动态规划

## 目标
- 在 `src/cx_main.cx` 预处理阶段实现函数式宏 `#define F(a, b) ...`（含多行续行 `\`、`#undef F` 与最多 4 层递归展开），支持 X-macro 展开（如 `CR_GATE_ROSTER(CR_GATE_ENUM)`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 315 项验收用例 `xmacro-fn-define-expand`，保持 315/315 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.40 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=315 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
