# cx 逻辑臂 v0.0.14 开发计划

## 目标
实现零初始化全局数组独立 `.bss` 虚拟零区分配（`Gen.bss_len` + `data_off = -1 - bss_off` 编码 + `cx_elf64.cx` `p_memsz = filesz + 64MB` 按需零映射），彻底消除大静态数组对 `MAX_RODATA` 与磁盘体积的占用，冲刺 7/7 文件全量联合自举。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.14 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `large-bss-global-16mb` 用例，全量达到 `291/291` 零失败；
(3) 7/7 文件全量联合自举越过 `cxm_ren[CXM_MAXU * CXM_MAXDECL][CXM_PATHW]`，验证是否直通生成 `cx-gen1`。
