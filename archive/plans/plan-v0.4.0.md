# plan-v0.4.0 (cx logic arm, v0.4.0 -> v0.5.0 roadmap)

基线: `v0.3.8` (`main = 2c7879b`, 公开 Latest Release, 6/6 目标原生编译运行 `rc=42` + 551/551 + 三代自举 `gen1==gen2==gen3` 884259 B)。
协同背景: `v0.5.xxx` 阶段 `cx` 仓将与 `unisacc` 仓合并（由 `agy0` 主导），`v0.4.x` 提前完成测试套件结构对齐与重型工具清零，降低合仓并轨摩擦。

## v0.4.0 (偶数公开发布里程碑: 测试套件对齐 + 重型生产工具清零)

(1) **测试套件提前对齐 `unisacc`（核心前置）**:
- 新增 `tests/batches.tsv`，完全沿用 `unisacc/tests/batches.tsv` 的 14 列 schema（`id`, `implementation`, `layer`, `source`, `mode`, `platform`, `budget_seconds`, `materials`, `entry`, `args`, `coverage`, `expect`, `headers`, `tier`），将 `cx` 仓现有 10 个可执行套件按 `product`/`contract`/`platform`/`interfaces` 分层登记。
- 新增 `tests/run.cx`，对齐 `unisacc` 的 `--list`、`--smoke`、`--all`、`--id <id>` 命令行合同（未覆盖或失败时非零退出），支持 `cx.com` 与 `unisacc.com` 双入口运行。
- 将 `tests/conform/check-cx-logic.cx` 现有 551+ 项断言按 `contract`/`product`/`negative`/`platform` 归类标注，便于 `v0.5.xxx` 由 `agy0` 直接合并批次表或按 `logic/nn` 双引擎调度。

(2) **重型生产工具清零**:
- `src/cx_codegen_x86_64.cx` 补齐局部定长指针数组花括号初始化（含函数调用元素），打通 `commit-own.cx`。
- 补齐 `register.cx`、`check-out-writers.cx`、`chain-ready.cx` 剩余编译与运行缺口。
- 双流（stdout+stderr）逐字节对拍从 8 个生产工具扩展至 12+ 个工具。

(3) **验收门槛**:
- `tests/run.cx --all` 全绿（560+ 项断言零失败）。
- `tools/check-selfhost.cx` 三代自举字节等价（`gen1==gen2==gen3`）。
- 6/6 系统切片 GitHub CI（`.github/workflows/cx-ape-matrix.yml`）全绿 -> 公开发布 `v0.4.0`。

## v0.4.2 -> v0.5.0 后续大粒度里程碑简表

| 版本 | 里程碑主题 | 核心交付 | 合仓衔接点 |
| :--- | :--- | :--- | :--- |
| `v0.4.2` | 6 目标 `-run` 与 IO 闭环 | `win/x86_64` 与 `win/arm64` PE32+ 增加最小 `kernel32.dll` 导入表（`GetStdHandle`/`WriteFile`/`ExitProcess`），6 切片 CI 升级为 `printf + return 42` | 6 目标原生 IO 与 `-run` 行为对齐 `unisacc` |
| `v0.4.4` | ARM64 生产级前端对齐 | `cx_codegen_arm64.cx` 补齐结构体按值拷贝、多维数组、`#pragma cx module/use` 与常用内置（`snprintf`/`fopen`/`fread`/`fwrite`/`malloc`/`free`），`lnx/arm64` 与 `osx/arm64` 实跑轻量生产工具 | ARM64 覆盖与 `unisacc` `contract`/`product` 层对齐 |
| `v0.4.6` | 官方签名与发布流水线复用 | 从 `unisacc` 迁移复用 macOS 公证签名与 Windows 代码签名工作流；增加 Release 资产 SHA256 清单；补齐 6 目标原生 APE 打包（含 `win/arm64`） | 发布与签名流水线直接对齐 `unisacc` |
| `v0.4.8` | 逻辑臂自托管全工具链 | 用纯 `cx.com` 自身跑完 `tests/run.cx --all`、`check-selfhost.cx`、`check-run-cache.cx`，消除 `cx` 仓对 `unisacc.com` 的硬依赖 | 独立自托管就绪，可无损并入双臂仓 |
| `v0.5.0` | 双臂合仓准备（`agy0` 主导） | 统一模块接口、CLI 参数、`--engine logic/nn` 切换协议与 `tests/batches.tsv` 合并口径 | 移交 `agy0` 主导 `cx + unisacc` 合仓与双形态发布 |
