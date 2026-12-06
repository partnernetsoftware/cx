# v0.0.59 动态规划（攻克 affected.cx 里程碑版：340 -> 344）

## 合批目标（4 项能力一次交付，彻底打通 affected.cx）
1. 全局数组逗号声明中后续标量项（如 `static int dirs[4096], dirvia[4096], ndirs;`）正确设 `elem_size = 0`。
2. 全局数组元素后缀自增/自减 `garr[k]++` / `garr[k]--`（1B/8B）。
3. 局部结构体数组元素任意深度嵌套点成员读取 `job[c].out.n`。
4. 全局结构体数组元素任意深度嵌套点成员读取 `dump_family[k].rows.p`。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.59 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=344 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
4. `cx.com /home/devali/repos/unisacc/tools/affected.cx -- --help` 零错误编译通过并执行退出码 0。
