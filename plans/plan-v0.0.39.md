# v0.0.39 动态规划

## 目标
- 支持多行续行预处理指令 `#define ... \` 跳过（`skip_ws` 识别 `\\\n` 与 `\\\r\n`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 314 项验收用例 `define-multiline-backslash`，保持 314/314 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.39 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=314 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
