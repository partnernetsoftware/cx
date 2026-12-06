# v0.0.55 动态规划

## 目标
- 支持结构体二级指针形参/局部变量下标箭头读取 `g[i]->field`（如 `Row **g; g[i]->wr`），推进 `unisacc/tools/derive.cx` 实跑编译。
- 新增第 330 项验收用例 `struct-double-ptr-idx-arrow`，达成 **330/330** 里程碑与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.55 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=330 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
