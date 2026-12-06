# v0.0.57 动态规划

## 目标
- 支持 `#define NAME IDENT`（别名常量宏）与 `#define NAME (IDENT op NUM)`（括号标识符常量表达式，如 `#define MAXBATCH TP_BATCH_CAP` 与 `#define BKEY_CAP (TP_BATCH_CAP * 2)`），推进 `unisacc/tools/affected.cx` 实跑编译。
- 新增第 332 项验收用例 `define-alias-and-paren-ident-expr`，保持 332/332 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.57 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=332 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
