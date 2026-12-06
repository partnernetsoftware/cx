# cx 逻辑臂 v0.0.33 开发计划

## 目标
支持括号强转结构体指针成员读取 `((const StructType *)y)->field`（在 `parse_primary` 括号表达式后处理 `->field`），继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.33 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `cast-const-struct-ptr-arrow` 用例，全量达到 `308/308` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `((const np_rel *)y)->rel;`。
