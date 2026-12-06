# v0.0.37 动态规划

## 目标
- 支持结构体成员复合赋值 `*=`、`/=`、`<<=`、`>>=`（如 `j->cap *= 2;`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 312 项验收用例 `struct-arrow-compound-mul-shift`，保持 312/312 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.37 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=312 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
