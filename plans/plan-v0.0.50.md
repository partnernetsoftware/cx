# v0.0.50 动态规划

## 目标
- 补齐零 libc 内置函数 `strspn`、`fputc`、`fgets`、`qsort`（纯 C prelude 注入），清零 `unisacc/tools/chain-ready.cx` 13 个未解析符号中的 4 个标准库符号。
- 新增第 325 项验收用例 `builtin-qsort-strspn-fputc-fgets`，达成 **325/325** 里程碑与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.50 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=325 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
