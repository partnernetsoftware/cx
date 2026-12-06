# v0.0.54 动态规划

## 目标
- 支持局部结构体指针数组元素箭头成员读取 `q[j]->field`（如 `Row *q[MAXR]; q[j]->weight < k->weight`），推进 `unisacc/tools/derive.cx` 实跑编译。
- 新增第 329 项验收用例 `local-struct-ptr-arr-arrow-read`，保持 329/329 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.54 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=329 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
