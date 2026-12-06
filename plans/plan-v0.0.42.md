# v0.0.42 动态规划

## 目标
- 补齐 Linux x86_64 常用 POSIX/套接字 errno 预置常量（`EPROTOTYPE`, `ESOCKTNOSUPPORT`, `EPFNOSUPPORT`, `ETOOMANYREFS`, `ENOMSG`, `EIDRM`, `ENOSTR`, `ENODATA`, `ETIME`, `ENOSR`, `ENOLINK`, `EMULTIHOP`, `EUSERS`, `EREMOTEIO`, `EDQUOT`, `ENOMEDIUM`, `EOWNERDEAD`, `ENOTRECOVERABLE`），推进 `unisacc/tools/chain-ready.cx` 实跑编译。
- 新增第 317 项验收用例 `preseed-posix-net-errnos`，保持 317/317 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.42 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=317 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
