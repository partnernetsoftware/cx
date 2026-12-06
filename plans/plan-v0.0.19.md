# cx 逻辑臂 v0.0.19 开发计划

## 目标
修复一元解引用 `*g->p` / `*s.p` 对结构体 `char *` 成员未识别 `field_is_cptr == 1`、误发 8 字节 `mov rax, [rax]` 而非 1 字节 `movzx rax, byte [rax]` 的代码生成缺陷（此前导致自举产物 `cx-gen1` 中 `*g->p == '('` 恒假），冲刺 `cx-gen1` 编译运行与 `gen1 == gen2` 完整自举字节等价！

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.19 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `deref-struct-char-ptr-field` 用例，全量达到 `295/295` 零失败；
(3) 7/7 全部源文件联合自举产出 `cx-gen1`，实测 `./cx-gen1 -o gen1-hello gen1-hello.cx` 编译并运行返回 `rc=42`，并实测 `gen1 -> gen2` 字节等价！
