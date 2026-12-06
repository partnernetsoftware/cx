# cx 逻辑臂 v0.0.18 开发计划

## 目标
修复预扫描循环（`cx_compile_x86_64` 第 6278 行）直接跳过 `#` 行导致 `#define` 宏常量未在 `typedef struct` 预扫描前注册的根因 bug（此前导致 `sizeof(Cg)` 误算为 7776 B 而非 ~11MB，致使 `cx-gen1` 堆越界段错误）：预扫描遇 `#` 改调 `skip_ws(g)` 同步注册 `#define`，实现 `cx-gen1` 真实编译运行与 `gen1 -> gen2` 自举验证。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.18 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `struct-field-define-len-sizeof` 用例，全量达到 `294/294` 零失败；
(3) 7/7 全部源文件联合自举产出 `cx-gen1`，实测 `./cx-gen1 -o gen1-hello gen1-hello.cx` 编译并运行返回 `rc=42`，并实测 `cx-gen1 -> cx-gen2` 自举等价。
