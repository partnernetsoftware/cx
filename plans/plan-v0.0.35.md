# cx 逻辑臂 v0.0.35 开发计划

## 目标
支持括号解引用结构体二级指针数组成员读写 `(*v)[idx].field`（读方向 `parse_primary` 与写方向 `parse_expr`），达成 **310/310** 里程碑，继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.35 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增第 310 项 `deref-ptr-idx-struct-member-rw` 用例，全量达到 `310/310` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `(*v)[*n].rel = ...`。
