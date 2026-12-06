# cx 逻辑臂 v0.0.28 开发计划

## 目标
预置 Linux `struct dirent`（精确对齐 `linux_dirent64` 内核布局）并按需注入零 libc `opendir`/`readdir`/`closedir`（基于 `SYS_getdents64` = 217），继续推进 `unisacc/tools/chain-ready.cx` 等真实目录遍历工具。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.28 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `builtin-opendir-readdir` 用例，全量达到 `303/303` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `struct dirent *e;`。
