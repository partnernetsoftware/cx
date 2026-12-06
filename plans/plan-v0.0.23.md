# cx 逻辑臂 v0.0.23 开发计划

## 目标
将纯逻辑臂 7/7 源文件两代自举（`gen0 -> gen1 -> gen2`）与字节级等价对比固化为仓内可执行 `.cx` 验收门 `tools/check-selfhost.cx`（零外部 python/shell 依赖），作为后续每版演进的常驻自举回归门。

## 验收标准
(1) 新增 `tools/check-selfhost.cx`，实跑 `unisacc.com tools/check-selfhost.cx -- /home/devali/repos/cx/cx.com /home/devali/repos/cx /home/devali/repos/cx/.cx-cache/selfhost` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)` 且 `rc=0`；
(2) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.23 (logic, 5-target APE)`；
(3) `tests/conform/check-cx-logic.cx` 全量达到 `298/298` 零失败。
