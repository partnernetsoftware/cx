# cx 逻辑臂 v0.0.16 开发计划

## 目标
补齐 `unisa_sha256_hex` 零 libc 别名（委托至内置 `cx_sha256_hex`），清零 7/7 全部源文件联合自举最后一个未定义符号，产出纯逻辑臂独立自举产物 `cx-gen1`，并实测 `cx-gen1` 运行与自编译验证。

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.16 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `builtin-unisa-sha256-hex` 用例，全量达到 `293/293` 零失败；
(3) 7/7 文件全量联合自举产出 `/home/devali/repos/cx/.cx-cache/cx-gen1`，实测 `./cx-gen1 --version` 与编译运行验证。
