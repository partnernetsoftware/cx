# cx 逻辑臂 v0.0.31 开发计划

## 目标
支持局部结构体数组/指针元素成员的嵌套下标读取 `d[ref].at[k]`，继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.31 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `local-struct-arr-member-idx-read` 用例，全量达到 `306/306` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `d[ref].at[k]`。
