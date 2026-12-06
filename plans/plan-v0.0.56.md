# v0.0.56 动态规划

## 目标
- 在顶层 `struct` 与 `typedef struct` 字段解析循环中支持函数指针字段（如 `void (*batch)(const tp_batch_view *, void *);`），推进 `unisacc/tools/affected.cx` 实跑编译。
- 新增第 331 项验收用例 `struct-void-fnptr-field`，保持 331/331 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.56 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=331 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
