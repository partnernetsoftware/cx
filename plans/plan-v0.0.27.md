# cx 逻辑臂 v0.0.27 开发计划

## 目标
支持二维数组形参 `char names[][64]`（解析第二维常量并存入 `LocalInfo.dim2`，支持行衰减 `names[i]` 与元素访问 `names[i][j]`），继续推进 `unisacc/tools/chain-ready.cx` 等真实仓内工具。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.27 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `param-2d-char-arr` 用例，全量达到 `302/302` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `char names[][64]`。
