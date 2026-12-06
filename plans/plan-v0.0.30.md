# cx 逻辑臂 v0.0.30 开发计划

## 目标
支持无括号解引用结构体指针成员 `sizeof *q->v` / `sizeof *q.v`（识别结构体指针、字节指针、32位整型指针与8字节标量指针的被指元素大小），继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.30 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `sizeof-deref-struct-member` 用例，全量达到 `305/305` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `sizeof *q->v`。
