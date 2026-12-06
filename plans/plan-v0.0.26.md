# cx 逻辑臂 v0.0.26 开发计划

## 目标
支持字符串字面量 `#define NAME "str"` 宏常量注册与表达式展开（如 `unisacc/tools/chain-ready.cx` 中的 `#define SELF_TARGET "lnx/x86_64"`），将 `cx.com` 真实工具覆盖进一步扩展至 `unisacc/tools/`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.26 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `define-str-macro` 用例，全量达到 `301/301` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `return SELF_TARGET;`。
