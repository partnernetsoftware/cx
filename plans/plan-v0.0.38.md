# v0.0.38 动态规划

## 目标
- 支持 `for` 循环初始化声明指针变量（如 `for (char *p = r.out; p && *p;)`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 313 项验收用例 `for-init-char-ptr-decl`，保持 313/313 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.38 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=313 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
