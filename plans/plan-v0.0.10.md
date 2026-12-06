# cx 逻辑臂 v0.0.10 开发计划

## 目标
继续推进纯逻辑臂 6 文件联合自编译（`cx_main`/`cx_elf64`/`cx_macho`/`cx_pe64`/`cx_codegen_arm64`/`cx_codegen_x86_64`），攻克写方向 `struct` 二维数组字段下标赋值（如 `g->goto_names[g->ngotos][63] = 0;`）。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.10 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `struct-2d-arr-field-write` 用例，全量达到 `287/287` 零失败；
(3) 6 文件联合自编译越过 `g->goto_names[g->ngotos][63] = 0;` 并记录下一处缺口。
