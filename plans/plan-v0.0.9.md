# cx 逻辑臂 v0.0.9 开发计划

## 目标
推进纯逻辑臂 6 文件联合自编译（加入 `src/cx_codegen_x86_64.cx`），攻克以下明确缺口:
(1) `struct` 定义内二维数组字段（如 `char fields[MAX_FIELDS][64];`）的布局解析与行衰减访问 `s->fields[i]`；
(2) 按需注入零 libc `strncpy`，清零 5 文件联合编译中最后一个标准库符号缺口。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.9 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `struct-2d-char-arr-field` 与 `builtin-strncpy` 用例，全量达到 `286/286` 零失败；
(3) 5 文件联合编译（`cx_main`/`cx_elf64`/`cx_macho`/`cx_pe64`/`cx_codegen_arm64`）不再报 `strncpy` 未定义，6 文件联合编译越过 `char fields[MAX_FIELDS][64];` 缺口。
