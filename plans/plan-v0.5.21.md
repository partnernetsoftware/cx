# plan-v0.5.21 (cx logic arm, v0.5.21 -> v0.5.26 连续奇偶节奏计划)

规则纠正:
- 严格按 +1 连续版本号开发（不跳过奇数版本）。
- 奇数版本（`v0.5.21`/`v0.5.23`/`v0.5.25`）: 开发 -> 仓内构建 `cx.com` -> 自托管 `tests/run.cx --smoke`（全量一致性 + 零 `unisacc.com` 三代自举 + 4/4 棘轮）-> `commit-blob.cx` 合入 `main` -> 打 tag 推送（不发 GitHub Release）。
- 偶数版本（`v0.5.22`/`v0.5.24`/`v0.5.26`）: 同样完成上述全流程后，上传草稿 Release（`cx.com` + `SHA256SUMS.txt`）-> 6/6 系统切片 GitHub CI 全绿 -> `gh release edit --draft=false --latest` 公开发布。

## 版本计划表

| 版本 | 奇偶性质 | 核心实质目标 | 验收标准 |
| :--- | :--- | :--- | :--- |
| `v0.5.21` | 奇数（内部 tag） | 定位并修复 `commit-own.cx --help` 运行期 `rc=139` 崩溃，使 2000 行 `commit-own.cx` 从「编译通过」升级为「端到端实跑 + stdout/stderr 双流对拍 `unisacc.com` 逐字节一致」 | `parity-commit-own` 双流逐字节等价 + `tests/run.cx --smoke` 3/3 全绿 |
| `v0.5.22` | 偶数（公开 Release） | 修复 `x86_64` 二维结构体数组下标点成员读（`rows[k][j].p`，解除 `register.cx` 阻塞）+ `register.cx` 端到端实跑推进 | `tests/run.cx --smoke` 3/3 全绿 + 6/6 CI + `SHA256SUMS.txt` 全绿 -> 公开 Release |
| `v0.5.23` | 奇数（内部 tag） | `win/x86_64` PE32+ 增加最小 `kernel32.dll` 导入表（`GetStdHandle`/`WriteFile`/`ExitProcess`），打通 Windows 原生 `puts`/`printf` 文本输出 | 本地 PE32+ 导入表结构校验 + `tests/run.cx --smoke` 3/3 全绿 |
| `v0.5.24` | 偶数（公开 Release） | `win/arm64` PE32+ 对齐最小 `kernel32.dll` 导入表，并将 6 系统切片 GitHub CI 从 `return 42` 升级为 `puts/printf + return 42` 真实输出验收 | 6/6 CI 全部校验真实文本输出 + `rc=42` + `SHA256SUMS.txt` 全绿 -> 公开 Release |
| `v0.5.25` | 奇数（内部 tag） | 定位并修复 `check-out-writers.cx` 与 `chain-ready.cx` 运行期 `rc=139`，将生产工具双流对拍扩展至 12+ 工具 | 12+ 生产工具双流逐字节等价 + `tests/run.cx --smoke` 3/3 全绿 |
| `v0.5.26` | 偶数（公开 Release） | 清理 `tests/batches.tsv` 中 `daily`/`release` 套件在纯 `cx.com` 下的运行覆盖，为 `agy0` 主导 `cx + unisacc` 合仓提供最完整的逻辑臂基线 | `tests/run.cx --smoke` 3/3 全绿 + 6/6 CI 全绿 -> 公开 Release |
