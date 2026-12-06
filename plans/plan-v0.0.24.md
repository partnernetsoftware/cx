# cx 逻辑臂 v0.0.24 开发计划

## 目标
完善零 libc `strtod`（支持小数部分与 `e`/`E` 科学计数法）及 `fwrite` 对 `stdout`/`stderr` 预置句柄的兼容，消除自举产物 `cx-gen2` 直跑 `check-cx-logic.cx` 时的 `sse2-double-arith-cmp` 与 stdout 写回差异。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.24 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `builtin-strtod-frac` 用例，全量达到 `299/299` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)` 且 `cx-gen2` 直跑 `sse2-double-arith-cmp` 通过。
