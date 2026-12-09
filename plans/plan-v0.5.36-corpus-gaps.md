# v0.5.36 x86_64 真实语料未支持项缺口表

基线对比: `d504d41` vs `2259852`（`v0.5.36` 分支），语料为 `~/repos/cx-pkgs/ports/*/*.cx`（17 个 port x 2 目标 = 34 项）。

截至 `b20f103` 的实测进展（4/4 棘轮 0 failed，`cxraw` 584/656，3-gen 自举 `gen1==gen2==gen3` 1,017,706 B PASS）:
- **8/8 `osx/x86_64` 仅拒绝项全部清零（8/8 PASS）**（提交 `eca608f`，全 6 目标统一可扩容 `cx_compile_growable` 替换 64KB 死缓冲，`csv-project`/`cx-exe-kind`/`jq-lite`/`patch-exact`/`sha256-manifest`/`strings-ascii`/`ustar-list`/`wc-bytes` 全部通过）。
- **6/6 全目标自编 `cx` 自身全部 PASS**（提交 `f16049e` + `b20f103`：`lnx/x86_64`、`osx/x86_64`、`win/x86_64`、`lnx/arm64`、`osx/arm64`、`win/arm64` 均已能由 `cx` 自身编译全部 10 个源文件产出原生可执行文件，`cx/src/` 零 `FILE *`/零 `fopen`）。
- `comm-bytes.cx` (`lnx/x86_64`): 已编译通过（`rc=0`，提交 `715fa8a`）。
- `curl.cx`: 已越过 `in.n--`（`715fa8a`），当前阻塞于 `SYN_LINGER l;`。
- `diff.cx`: 已打通全部 `pkgs/regex/regex.cx`（2007 行）、`enum Tag` 字段/局部变量、未定第一维 2D 字符数组、`'\033'` 八进制字符字面量、结构体复合字面量主表达式（`f7ec596`..`b9eac0e`）。
- `fd.cx`/`grep.cx`/`rg.cx`: 已越过 `(RxShape){1, 1}` 及 `pkgs/regex/regex.cx`。

原基线结果摘要:
- 已编译且字节完全一致（0 diffs）: 12 项（`bytecmp` x2、`hex-bytes` x2、`csv-project`/`cx-exe-kind`/`jq-lite`/`patch-exact`/`sha256-manifest`/`strings-ascii`/`ustar-list`/`wc-bytes` 仅 `lnx/x86_64`）。
- 旧/新 `cx` 均不支持（`rc1=1 rc2=1`）: 22 项，详见下表。

## 未支持项清单（22 项）

| 序号 | 语料路径 | 目标 | 退出码 | 归类 | 首个报错位置/原因 |
|---|---|---|---|---|---|
| 1 | `cx-pkgs/ports/comm-bytes/comm-bytes.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `left.path<<<[0]`（结构体值成员下标） |
| 2 | `cx-pkgs/ports/comm-bytes/comm-bytes.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `left.path<<<[0]`（结构体值成员下标） |
| 3 | `cx-pkgs/ports/curl/curl.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `<<<in.n--`（结构体值成员后缀自减） |
| 4 | `cx-pkgs/ports/curl/curl.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `<<<in.n--`（结构体值成员后缀自减） |
| 5 | `cx-pkgs/ports/diff/diff.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `--<<<*r->remaining`（解引用指针成员前置自减） |
| 6 | `cx-pkgs/ports/diff/diff.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `--<<<*r->remaining`（解引用指针成员前置自减） |
| 7 | `cx-pkgs/ports/fd/fd.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `(RxShape)<<<{1, 1}`（C99 复合字面量） |
| 8 | `cx-pkgs/ports/fd/fd.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `(RxShape)<<<{1, 1}`（C99 复合字面量） |
| 9 | `cx-pkgs/ports/grep/grep.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `(RxShape)<<<{1, 1}`（C99 复合字面量） |
| 10 | `cx-pkgs/ports/grep/grep.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `(RxShape)<<<{1, 1}`（C99 复合字面量） |
| 11 | `cx-pkgs/ports/gzip-check/gzip-check.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `offs[length[s]]++] = s; <<<return left;`（嵌套下标自增赋值） |
| 12 | `cx-pkgs/ports/gzip-check/gzip-check.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `offs[length[s]]++] = s; <<<return left;`（嵌套下标自增赋值） |
| 13 | `cx-pkgs/ports/rg/rg.cx` | `lnx/x86_64` | rc=1 | x86_64 codegen 语法 | `(RxShape)<<<{1, 1}`（C99 复合字面量） |
| 14 | `cx-pkgs/ports/rg/rg.cx` | `osx/x86_64` | rc=1 | x86_64 codegen 语法 | `(RxShape)<<<{1, 1}`（C99 复合字面量） |
| 15 | `cx-pkgs/ports/csv-project/csv-project.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 16 | `cx-pkgs/ports/cx-exe-kind/cx-exe-kind.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 17 | `cx-pkgs/ports/jq-lite/jq-lite.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 18 | `cx-pkgs/ports/patch-exact/patch-exact.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 19 | `cx-pkgs/ports/sha256-manifest/sha256-manifest.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 20 | `cx-pkgs/ports/strings-ascii/strings-ascii.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 21 | `cx-pkgs/ports/ustar-list/ustar-list.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
| 22 | `cx-pkgs/ports/wc-bytes/wc-bytes.cx` | `osx/x86_64` | rc=1 | osx/x86_64 目标拒绝 | `cx: osx/x86_64 logic compiler rejected input`（`lnx/x86_64` 已过） |
