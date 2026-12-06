# v0.0.47 动态规划

## 目标
- 支持全局结构体数组成员指针/数组字段的嵌套下标读取 `tab_specs[k].argv[c]`（按 `field_is_cptr` 自动区分 1B/4B/8B 步长），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 322 项验收用例 `global-struct-arr-ptr-member-idx`，保持 322/322 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.47 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=322 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
