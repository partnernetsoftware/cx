# plan-v0.5.0-merge (cx + unisacc dual-arm merge handoff for agy0)

状态: 就绪移交 `agy0` 主导（实际跨仓合仓前需项目所有者一行确认）。
当前逻辑臂基线: `v0.5.0`（6/6 目标原生编译运行 `rc=42` + 554/554 + 零 `unisacc.com` 依赖三代自举 `gen1==gen2==gen3` + 14 列 `tests/batches.tsv` + `tests/run.cx`）。

## 1. 合仓范围
(1) 目录并轨: `cx` 仓保留纯逻辑臂源码（`src/`），迁入 `unisacc` 的 NN 臂、标准库（`cx/`、`ext/`）与工具链（`tools/`）。
(2) CLI 统一: 支持 `--arm=logic|auto|nn` 与 `--engine=logic|auto|nn` 双写法；逻辑臂单形态下 `--engine=nn` 明确返回码 2。
(3) 测试套件并轨: 两侧共享 14 列 `tests/batches.tsv` schema 与 `tests/run.cx --list/--smoke/--all/--id/--runner` 入口，按 `layer`（`interfaces`/`contract`/`product`/`negative`/`properties`/`library`/`platform`）与 `tier`（`commit`/`daily`/`release`）统一调度。
(4) 发布流水线并轨: 复用 `unisacc` 的 macOS 公证签名与 Windows 代码签名工作流，保留 `.github/workflows/cx-ape-matrix.yml` 的 6/6 原生编译运行 + `SHA256SUMS.txt` 校验门。

## 2. 回滚方案
(1) 合仓全程在独立分支 `v0.5.x-merge`（worktree）执行，不直接重写 `cx` 或 `unisacc` 的 `main` 历史。
(2) `v0.5.0` 与 `v0.4.8` 公开 Release tag 及资产（`cx.com` + `SHA256SUMS.txt`）永久保留；如合仓后任一门控退化，直接将 `main` 回退至 `v0.5.0` tag（或独立发布 `cx-logic` 分支），零数据丢失。
