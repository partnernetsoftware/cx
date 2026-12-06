# cx 逻辑臂 v0.0.12 开发计划

## 目标
将 `src/cx_codegen_x86_64.cx` 的 `MAX_RODATA` 从 1MB 扩至 8MB（`8388608`），以容纳 `src/cxmod.c` 中的多组 1MB 级全局静态缓冲区（`cxm_src`/`cxm_cmp`/`cxm_out`），推进 7/7 文件全量联合自举。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.12 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `large-global-buf-2mb` 用例，全量达到 `289/289` 零失败；
(3) 7/7 文件全量联合自编译越过 `char cxm_src[CXM_SRCMAX + 1];` 并记录下一处缺口或直接产出 `gen1`。
