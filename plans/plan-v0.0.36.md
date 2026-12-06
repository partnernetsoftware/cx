# v0.0.36 动态规划

## 目标
- 支持局部字符指针数组双下标字节写入 `col[i][j] = expr`（`char *col[N]; col[p][cl[p]] = 0;`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 311 项验收用例 `local-char-ptr-arr-2d-write`，保持 311/311 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.36 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=311 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
