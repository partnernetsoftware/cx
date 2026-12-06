# cx 逻辑臂 v0.0.11 开发计划

## 目标
修复局部变量名与 `struct` 标签名同名时（如 `StructInfo *tm` 与预置 `struct tm`），`tm->field_off[0] = 0;` 被 `parse_stmt` 误判为结构体类型声明的歧义，冲刺 6 文件联合自编译全通过。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.11 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `local-var-same-name-as-struct-tag` 用例，全量达到 `288/288` 零失败；
(3) 6 文件联合自编译（`cx_main`/`cx_elf64`/`cx_macho`/`cx_pe64`/`cx_codegen_arm64`/`cx_codegen_x86_64`）越过 `tm->field_off[0] = 0;`。
