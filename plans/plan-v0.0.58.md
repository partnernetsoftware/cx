# v0.0.58 动态规划（大粒度里程碑合批版：332 -> 340）

## 合批目标（8 项能力一次交付）
1. `*dst = (Type){0}` 解引用结构体指针复合字面量清零。
2. `for (StructType *p = expr; ...)` 循环初始化声明结构体指针变量。
3. 全局 8B 指针数组元素二次字节下标读取（如 `model_names[m][k][0]`）。
4. 前向声明 `typedef struct Tag Alias;`。
5. 前向声明预占 `StructInfo` 槽位并在真实 `struct Tag { ... }` 定义时原地复用（支持互引用链式 `d->edge->path = 0`）。
6. `(*slot)->field` 括号解引用结构体二级指针箭头读取。
7. `links[k] = (Type){ e0, e1, ... }` 结构体数组元素复合字面量赋值。
8. `seen[k]->field = expr` 局部结构体指针数组/二级指针元素箭头写入。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.58 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=340 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
