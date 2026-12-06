# v0.0.46 动态规划

## 目标
- 支持局部无尺寸结构体数组花括号初始化器中的运行时表达式字段初值（如 `CrTabSpec tab_specs[] = { { CR_G_1_REV, g_status, "rev", 9 }, ... };`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 321 项验收用例 `local-struct-arr-runtime-init`，保持 321/321 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.46 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=321 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
