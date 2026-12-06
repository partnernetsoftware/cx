# cx 逻辑臂 v0.0.13 开发计划

## 目标
支持 3 维全局数组声明与下标访问（`char cxm_usym[D1][D2][D3]` 布局、`arr[i][j]` 衰减为 `char *`、`arr[i][j][k]` 读写），越过 `src/cxmod.c` 的 3 维全局数组缺口，继续推进 7/7 文件全量联合自举。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.13 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `global-3d-char-arr` 用例，全量达到 `290/290` 零失败；
(3) 7/7 文件全量联合自举越过 `cxm_usym[CXM_MAXU][CXM_MAXDECL][CXM_SYMW]`。
