# cx 逻辑臂 v0.0.20 开发计划

## 目标
修复 `&g->structs[i]` / `&s.structs[i]` 取内联结构体数组元素地址时仅查 `field_psid` 而漏查 `field_sid >= 0`、误用 `stride = 8` 而非结构体步长的代码生成缺陷（此前导致 `cx-gen1` 中 `StructInfo *st = &g->structs[g->nstructs]` 地址错位、`find_struct` 找不到 `FnInfo`），冲刺 `gen1 == gen2` 字节级完全等价自举！

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.20 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `addr-of-inline-struct-arr-elem` 用例，全量达到 `296/296` 零失败；
(3) 7/7 全部源文件联合自举实测 `gen0 -> gen1 -> gen2`，验证 `cmp -s cx-gen1 cx-gen2` 字节级等价！
