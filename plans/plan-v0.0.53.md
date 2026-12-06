# v0.0.53 动态规划

## 目标
- 修复局部结构体指针数组元素赋值（如 `Row *q[MAXR]; q[nq++] = &rows[ord[i]];`）被误判为结构体值拷贝的问题（`is_cptr_arr = 2` 区分指针数组与值数组），推进 `unisacc/tools/derive.cx` 实跑编译。
- 新增第 328 项验收用例 `local-struct-ptr-arr-assign`，保持 328/328 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.53 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=328 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
