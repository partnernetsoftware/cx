# v0.0.48 动态规划

## 目标
- 支持局部无首维二维指针数组声明与花括号初始化 `char *compile[][8] = { { ... }, ... };`，并补齐局部二维 8B 指针数组单下标行衰减 `compile[i]` 与双下标读取 `compile[i][j]`，推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 323 项验收用例 `local-unsized-2d-ptr-arr-init`，保持 323/323 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.48 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=323 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
