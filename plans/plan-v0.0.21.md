# cx 逻辑臂 v0.0.21 开发计划

## 目标
修复内联结构体数组成员中二维数组字段单下标行衰减 `g->structs[sid].fields[i]`（当 `field_dim2[fi2] > 0` 时误按 1D `char` 下标发出 `movzx rax, byte [rcx+rax]`，导致 `cx-gen1` 中 `find_field_idx` 把首字符当作指针传给 `strcmp` 引发段错误），冲刺 `cx-gen1` 通过 `check-cx-logic.cx` 并完成 `gen1 == gen2` 字节级完全等价自举！

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.21 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `struct-arr-member-2d-row-decay` 用例，全量达到 `297/297` 零失败；
(3) 7/7 全部源文件联合自举实测 `gen0 -> gen1 -> gen2`，验证 `cmp -s cx-gen1 cx-gen2` 字节级完全等价！
