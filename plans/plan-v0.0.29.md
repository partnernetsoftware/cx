# cx 逻辑臂 v0.0.29 开发计划

## 目标
支持括号常量表达式 `#define NAME (A << B)` / `(A + B)` / `(A * B)` 宏求值与注册（如 `unisacc/tools/cxlib/runneridentity.cx` 中的 `#define RN_IDCAP (1L << 18)`），继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.29 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `define-paren-shift-macro` 用例，全量达到 `304/304` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `t = malloc(RN_IDCAP);`。
