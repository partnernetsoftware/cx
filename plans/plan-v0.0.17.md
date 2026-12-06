# cx 逻辑臂 v0.0.17 开发计划

## 目标
修复 `cx_compile_x86_64` 中 `static Cg g;`（约 11MB+）在自举产物 `cx-gen1` 中被分配到栈帧导致的段错误：改为堆上 `calloc(1, sizeof(Cg))` 指针访问 `Cg *g`（与前面 5400 行保持一致），让 `cx-gen1` 实现真实编译运行并验证 `gen1 -> gen2` 自举链路。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.17 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 全量达到 `293/293` 零失败；
(3) 7/7 全部源文件联合自举产出 `cx-gen1`，实测 `./cx-gen1 -o gen1-hello gen1-hello.cx` 编译并运行返回 `rc=42`。
