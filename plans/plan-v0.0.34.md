# cx 逻辑臂 v0.0.34 开发计划

## 目标
支持多重解引用 `sizeof **v`（将 `int is_deref = eat_ch(g, '*');` 扩展为 `while (eat_ch(g, '*')) is_deref++;`），继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.34 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `sizeof-double-deref` 用例，全量达到 `309/309` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `sizeof **v`。
