# cx.com (逻辑臂) v0.0.1 开发计划

## 1. 版本定位

- 版本号: `v0.0.1`（`v0.0.xx` 系列首版，目标终点 `v0.1.0` 为功能全面对标对齐 `unisacc.com` NN 臂）
- 开发仓: `/home/devali/repos/cx`（`main` 分支）
- 产物路径: `/home/devali/repos/cx/cx.com`（5 目标自包含 APE，零 NN 权重、零外部 gcc/clang）

## 2. 本版目标（v0.0.1 基线冻结与版本号落地）

(1) 建立唯一版本号事实源
- 新增 `/home/devali/repos/cx/VERSION`，单行内容 `0.0.1`。
- 在 `src/cx_main.cx` 实现 `--version` / `-V`，输出 `cx 0.0.1 (logic, 5-target APE)` 并返回 `rc=0`。
- `run-cache` 键继续混入 `cx.com` 自身 `st_size` + `st_mtime`，确保每次重建自动失效旧缓存。

(2) 收口 M252（`execv` 透传 `environ` 与指针常量强转）
- 修复 `tests/conform/check-cx-logic.cx` 中 `cast-ptr-const-and-execv-env` 用例在 `cx.com` 下的编译问题（`(char *const *)` 强转与局部 `char *const *` 声明兼容）。
- 确认 `cx.com` 端到端运行 `tests/check-ratchets.cx` 成功调度全部 4 个棘轮工具。

(3) 冻结 `v0.0.1` 验收基线并打 tag
- 仓内重建 5 目标 `cx.com`（`lnx/x86_64`, `lnx/arm64`, `osx/x86_64`, `osx/arm64`, `win/x86_64`）。
- 全量对拍回归 `tests/conform/check-cx-logic.cx` 达到 `279/279` 全绿（含 `--version` 验收项与 M252 验收项）。
- 抽检真实 `cx-pkgs` 包仓代表项（`pkgs/net/check-ws.cx`, `pkgs/mail/check-smtp.cx`, `pkgs/http/check-httpc.cx`, `pkgs/argx/check-args.cx`, `pkgs/log/check-errormon.cx`）全部精确 `rc=0`。
- 通过 `tools/commit-blob.cx` 提交推送至 `cx origin/main`，并打 tag `v0.0.1`。

## 3. 写域与禁区

- 写域:
  - `/home/devali/repos/cx/VERSION`
  - `/home/devali/repos/cx/plans/plan-v0.0.1.md`
  - `/home/devali/repos/cx/src/cx_main.cx`
  - `/home/devali/repos/cx/src/cx_codegen_x86_64.cx`
  - `/home/devali/repos/cx/tests/conform/check-cx-logic.cx`
- 禁区:
  - 不改动工作区计划保留的 `tools/cxcc.cx` 差异。
  - 不删断言、不缩覆盖、不放宽时限；不在 `/tmp/` 建工作目录。

## 4. 验收命令与预期

(1) 5 目标仓内构建:
```sh
rm -rf /home/devali/repos/cx/.cx-cache/stage && cd /home/devali/repos/cx && \
  /home/devali/repos/unisacc/unisacc.com /home/devali/repos/cx/tools/build-cx-ape.cx -- \
  /home/devali/repos/unisacc/unisacc.com /home/devali/repos/unisacc/tools/ape-pack.cx \
  /home/devali/repos/cx/.cx-cache/stage /home/devali/repos/cx/cx.com
```
预期: `rc=0`，输出 `/home/devali/repos/cx/cx.com`（约 3.6 MiB）。

(2) 版本号输出验收:
```sh
sh /home/devali/repos/cx/cx.com --version
```
预期: `rc=0`，输出 `cx 0.0.1 (logic, 5-target APE)`。

(3) 全量对拍回归:
```sh
/home/devali/repos/unisacc/unisacc.com /home/devali/repos/cx/tests/conform/check-cx-logic.cx -- \
  /home/devali/repos/cx/cx.com /home/devali/repos/unisacc/unisacc.com
```
预期: `rc=0`，`CX_LOGIC_CHECK pass=279 fail=0`。

(4) 真实包仓抽检:
预期: `pkgs/net/check-ws.cx`、`pkgs/mail/check-smtp.cx`、`pkgs/http/check-httpc.cx`、`pkgs/argx/check-args.cx`、`pkgs/log/check-errormon.cx` 全部 `rc=0`。

## 5. 后续版本阶梯（v0.0.1 -> v0.1.0）

| 版本 | 主题 | 核心交付 |
| --- | --- | --- |
| `v0.0.1` | 版本号落地与当前基线冻结 | `VERSION`、`--version`、M252 收口、279/279 对拍全绿、37 个 `cx-pkgs` 基准绿包仓 100% `rc=0` |
| `v0.0.2` | `unisacc` 工具链打通 | 跑通 `tools/status.cx`、`tools/chain-ready.cx`、`tools/devsvc.cx` 等核心工具，修齐 `printf` `%llu`/`%llx` |
| `v0.0.3` | 完整 SSE2 浮点算术 | `double`/`float` `addsd`/`subsd`/`mulsd`/`divsd`/`ucomisd`、浮点字面量、`%f`/`%g` 格式化 |
| `v0.0.4` | 纯逻辑臂自举 | 用 `cx.com` 编译 `src/cx_*.cx` 自身并完成两代等价验证 |
| `v0.0.5` | 多目标后端对齐 | `lnx/arm64`、`osx/x86_64`、`osx/arm64`、`win/x86_64` 后端对齐 x86_64 工程子集与跨目标对拍 |
| `v0.0.6` | 代码卫生与棘轮清零 | 清理 `src/cx_*.cx` 的 `#include` 与 raw libc 调用，通过 `check-ratchets.cx` 全部棘轮门控 |
| `v0.1.0` | 功能全面对标 `unisacc.com` | 完整覆盖 `unisacc.com` CLI、模块系统、跨 5 目标编译与 `-run`、包仓与工具链全量回归、自举与棘轮全绿 |
