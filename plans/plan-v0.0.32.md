# cx 逻辑臂 v0.0.32 开发计划

## 目标
支持结构体数组元素值拷贝右值为结构体点成员下标 `wires[qi] = lines.v[idx];`（补齐与 `lines->v[idx]` 对称的 `.` 分支），继续推进 `unisacc/tools/chain-ready.cx`。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.32 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `struct-arr-copy-from-dot-field-idx` 用例，全量达到 `307/307` 零失败；
(3) `tools/check-selfhost.cx` 实跑输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical)`；
(4) `cx.com` 复测 `unisacc/tools/chain-ready.cx` 越过 `wires[qi] = lines.v[start + qi];`。
