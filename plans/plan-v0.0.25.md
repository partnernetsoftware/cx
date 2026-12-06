# cx 逻辑臂 v0.0.25 开发计划

## 目标
落地双臂 CLI 选臂接口契约（`--arm=logic|auto|nn`），对齐三仓联调规范，并达成 `check-cx-logic.cx` **300/300** 里程碑：
(1) `--arm=logic` 与 `--arm=auto` 走纯逻辑臂；
(2) `--arm=nn` 在纯逻辑臂产物中明确拒绝（`rc=2`），绝不静默回退；未知 `--arm=` 值明确拒绝（`rc=2`）。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.25 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增第 300 项 `arm-cli-contract` 用例，全量达到 `300/300` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`。
