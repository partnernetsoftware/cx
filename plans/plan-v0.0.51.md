# v0.0.51 动态规划

## 目标
- 补齐零 libc 内置 `popen`/`pclose`、`cx_run_timeout`、`cx_walk` 与 5 个非本机目标死分支桩（`syt_clock_get`, `syt_local_win`, `sytime_host_sc6`, `syposix_host_sc6`, `syproc_host_sc6`），清零 `unisacc/tools/chain-ready.cx` 全部 13 个未解析符号，冲击纯逻辑臂 `cx.com` 真实编译运行 15,000+ 行生产工具 `chain-ready.cx`！
- 新增第 326 项验收用例 `builtin-popen-pclose-cx-run`，保持 326/326 零失败与两代自举字节等价。

## 验收门
1. 仓内 5 目标构建 `/home/devali/repos/cx/cx.com`，`--version` 输出 `cx 0.0.51 (logic, 5-target APE)`。
2. `tests/conform/check-cx-logic.cx` 输出 `CX_LOGIC_CHECK pass=326 fail=0`。
3. `tools/check-selfhost.cx` 输出 `SELFHOST_CHECK PASS (gen1==gen2 byte-identical, ...)`。
4. `cx.com /home/devali/repos/unisacc/tools/chain-ready.cx -- --help` 真实编译并输出帮助信息！
