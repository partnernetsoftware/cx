# v0.0.45 动态规划

## 目标
- 支持 `sizeof "str"` 与 `sizeof("str")` 字符串字面量大小求值（含转义与相邻拼接，返回 `strlen + 1`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 320 项验收用例 `sizeof-str-literal`，达成 **320/320** 里程碑与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.45 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=320 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
