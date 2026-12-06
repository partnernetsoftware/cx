# cx 逻辑臂 v0.0.15 开发计划

## 目标
支持函数体内局部 `extern ...;` 原型声明跳过与零 libc `realpath` 按需注入，冲刺 7/7 文件全量联合自举产出 `cx-gen1`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.15 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `local-extern-decl-and-realpath` 用例，全量达到 `292/292` 零失败；
(3) 7/7 文件全量联合自举越过 `extern char *realpath(...)`，验证是否产出 `cx-gen1` 并记录结果。
