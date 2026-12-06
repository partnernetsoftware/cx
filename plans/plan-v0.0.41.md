# v0.0.41 动态规划

## 目标
- 在 `src/cx_main.cx` 函数式宏替换循环中支持 `#param` 字符串化运算符（将 `#x` 展开为 `"arg"`，支持 `\"` 与 `\\` 转义），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 316 项验收用例 `fn-macro-stringify`，保持 316/316 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.41 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=316 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
