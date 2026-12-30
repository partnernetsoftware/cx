# unisacc 工具迁移盘点

基点：unisacc `f764afc4de3d583e5e7470e4aba8d2d6dc99c01f`，对照 cx `b1ec80ef297941c7110241f922d78140a3611377`。只读 `git ls-tree` 与 `git archive`，按路径而非 realpath 计数。包括 `tools/` 递归全部 `.cx`，按 basename 排除 `check-*.cx`；另报根层独立入口数。检查器不在迁移清单内；迁入工具时单独搬其真实合同测试。子目录里的私有模块或夹具不作为独立工具迁移；依赖表中标出的必要模块按用途另行提取。结果是迁移决策，不是删除计划。

| 分类 | 根层入口 | 递归计数 | 合同 |
| --- | ---: | ---: | --- |
| MIGRATE | 20 | 20 | 通用开发能力；移植行为与测试，不整包搬 unisacc 配置。 |
| DROP | 602 | 839 | 依细分类留在原仓；尚无 cx 消费者证明的工具也不随迁。 |
| SUPERSEDED | 17 | 17 | 替代项覆盖 cx 所需职责，不承诺旧 CLI、格式或所有选项兼容。 |

(1) 首轮：`edit-span`、`cx-lint`、`doc-links`、`csv2tsv`、`reserved-names`。验收包括锚点不符不写、真错误诊断、路径与换行边缘、退出码与老接口的必要兼容。

(2) 第二轮：`refactor`、`symindex`、`func-callgraph`、`use-path`、`tool-index`、`tool-inventory`。共用 cx 的模块解析与测试目录；词法图不可冒称跨翻译单元的解析结果。索引以冻结输入生成，`--check` 拒绝过期输出。

(3) 单独验收写操作：`derive`、`own-diff`、`commit-own`、`guard-hook`。前两类能力中优先只读预览；`derive` 接 cx 生成器清单，默认只检查，显式写入才串行。提交只提取自己的行；工作区守卫只做误操作保护，不替代 CI，不移植旧分支和冻结政策。依赖表列的是观察到的 `cxlib`/`dv` 模块边，不把原仓的表与路径当成通用 API；`runnerprep` 等原仓材料依赖按 cx 门表重接。

`register` 不搬旧批次注册表。`devsvc*` 不整搬，见 `devsvc-eval.md`。旧发布列车非迁移对象，cx 自有 `tools/release-gate.cx`、`tools/verify-public-release.cx` 和 `tools/post-release.cx`。格式验证、Tape 盘点、规模裕量与规则迁移放在首轮之后独立验收。

## DROP 分组与理由

| 组 | 代表 | 不搬原因 |
| --- | --- | --- |
| D01 旧服务与调度 | `devsvc-core.cx`, `dvledger.cx`, `flowrun.cx`, `evidence-bundle.cx` | 锁、事件、旧账本和写代理依赖 unisacc 仓协议；cx 保留无服务的最短操作路径。 |
| D02 应用素材 | `gen-s0-bow.cx`, `gen-font.cx`, `gen-uxe-pages.cx`, `csih-ape.cx` | 生成场景、字体、UI 素材或应用产物，不是编译器研发依赖。 |
| D03 旧构造与发布线 | `chain-run.cx`, `release-train` 相关入口、`freeze-cut.cx`, `s9-nightly.cx` | 阶段、冻结与签收基于原仓候选及 s9；cx 使用自己的发布门、事实表和 CI。 |
| D04 旧 NN/材料/目标模型 | `net-gen.cx`, `kernel-build.cx`, `gold-partition-material.cx`, `tape-units-gen.cx` | 原仓 `exec/`、权重、kernel/路线、记录与原格式绑死；P5/P8 只提取已经另列的泛用检查。 |
| D05 原仓派生表与盘点 | `chain-facts-gen.cx` 属 D03；本组如 `arity-gen.cx`, `gen-header-idents.cx`, `ucn-pp-gen.cx` | 生成绑定原仓事实 schema 的表；需要时从 cx 权威 schema 重写，不复制产物身份。 |
| D06 专项测量或实验 | `measure-u14-host-cost.cx`, `dep-split-probe.cx`, `mutate-devfast.cx` | 衡量历史候选、私有产物或开发快车道；迁基准合同，不搬历史探针。 |
| D07 旧工具链与运行时 | `cx-driver-build.cx`, `cx0-extract.cx`, `object-ld-cases.cx` | 依赖旧 driver、runtime、目标链接器或输入树；不是 cx 双后端现用的构造链。 |
| D08 其它维护辅助 | `disk-roots.cx`, `storage-report.cx`, `contact-age.cx`, `tsv-lint.cx` | 站点维护、一次性取证或原仓专用规则；这个剩余组不等于代码无价值，需先举证 cx 消费者及独立验收再提升。 |
| D09 私有模块 | `tools/cxlib/runnerprep.cx`, `tools/dv/procid.cx` | 不迁独立入口；只有迁移工具依赖闭包中的部分可提取。 |
| D10 子目录实现或夹具 | `tools/install-fixes/`, `tools/lab-loader/`, `tools/symindex/` | 保留原环境的修补和夹具；迁移时只提取所选入口真正消费的合同与模块。 |

## 十三项棘轮的逐条裁定

`ratchets.cx` 列为 MIGRATE，指迁移下列规则而不是旧执行器。单表执行器不等于规则存在。以下 MIGRATE 均指新建 `cx-lint` 规则或其语义适配，非声称已实现。

| 原规则 | cx 去向 | 合同与边界 |
| --- | --- | --- |
| cxraw | MIGRATE `cx-lint:raw-host-call` | 对上层直接内存、文件、进程、环境调用做词法扫描；权威 L0 清单供豁免，宽匹配不算。 |
| cxinclude | `tools/check-no-include.cx` | 上层 `.cx` 禁止新增 include；L0 在 cx-pkgs 管理，旧基线路径不迁。 |
| cxapis | MIGRATE `cx-lint:unsafe-libc` | 审查 `strcpy/strcat/sprintf/gets` 调用，不把注释/字符串当调用。 |
| cxtrunc | MIGRATE `cx-lint:discarded-size-result` | 区分忽略返回值的格式化与长度受限的文本/拷贝操作，按 API 语义核查，不照搬 `memcpy` 假设。 |
| cxlibc | MIGRATE `cx-lint:host-symbol-layer` | 解析外部宿主符号的归属；`check-libc-parity` 核生成/触发预算并非此规则。 |
| cxplatform | #488 `tools/check-platform-ifdef.cx` 加 MIGRATE `cx-lint:raw-syscall` | #488 已封待合，管平台守卫；原始 syscall 不由该门覆盖，须独立检查。 |
| srcshape | MIGRATE `cx-lint:source-shape-report` | 报长函数、分支密度与扩散，不搬旧行数限额；语义或维护回归另走已有门。 |
| coreapi | MIGRATE `cx-lint:export-surface` | 对比导出名与签名；`check-seed-ifaces` 只覆盖 seed 接口，不能代替上层模块 API。 |
| verwriter | MIGRATE `cx-lint:record-writer` | 校验同版本身份记录只有一个逻辑写方，不是检查 VERSION 数字。 |
| aluiwidth | MIGRATE `cx-lint:tape-width` | 以 Tape op 宽度标记检查容易截断的乘法/位移；旧 ALUI 表原格式留原仓，`check-tape-safety` 不替代此专项。 |
| outdep | MIGRATE `cx-lint:artifact-dependency` | 拒绝检查依赖旧 `out/` 残留。读旧产物与禁止写入是两个规则。 |
| check-literal | MIGRATE `cx-lint:fact-literal` | 只对已经建模的 Tape/ABI 字段查使用点与事实来源；不把全部数字列为违规。 |
| net-deps | MIGRATE `cx-lint:fact-input-edges` | 用 cx 生成器或 Tape 输入关系复核触达范围；原 NN manifest 和旧批次失效索引不搬。 |

## 重点重审

| 项 | 判定和验收 |
| --- | --- |
| `formats-elf-text` | MIGRATE：P8 原始 ELF64 ET_REL `.text` 提取，`size-breakdown` 只测面积；含损坏、截断和无 `.text` 负例。 |
| `formats-macho-pe` | MIGRATE：保留 load commands、签名、节、导入及重定位的结构证据；`check-pe64-iat-layout` 只验启动 IAT，六目标生成相等也不证明容器正确。先从 `netpack` 解耦字节读取。 |
| `tape-gap` | MIGRATE：P5 按目标列未降低 syscall 与 ABI 形态，消费 cx Tape 和 `facts/tape-lower-abi.tsv`，不搬旧映射。验已知 gap 与无 gap 双臂。 |
| `bound-headroom` | MIGRATE 范式：按 cx 门实际耗时与表内限额列剩余量；旧 `chaincall` 仅是来源依赖，不必搬，且不能借报表提高限额。 |
| `gen-header-idents` | DROP D05：原任务给旧随带头全集和 H1 缓存键建索引；cx 已去上层 include，若 P4/P8 真需虚拟头索引应基于 cx 权威虚拟头另立。 |
| mutation 相关 | `mutation-gate` SUPERSEDED：运行真实变异和合同；`mutate-devfast` DROP D06：旧快车道和分片配置不复用。任何新变异应进入 cx 目录而不是搬旧驱动器。 |
| `check-out-writers` | 不计非检查入口；MIGRATE 成 `cx-lint:artifact-writer`，查未授权写入路径；`check-workspace` 的 Git 工作区清洁不能覆盖。以仓根临时目录的真正写入负控验证。 |
| table-index | 无独立入口；MIGRATE `tool-index` 的表索引生成分支。#490 验表格式和消费边但不是索引。保留可复现顺序和表/消费者的行，不复制 `build/table-index.tsv`。 |

## SUPERSEDED 能力及尚缺合同

原先 18 项中 `ratchets` 改列 MIGRATE，因此以下为全部 17 项。替代只指当前 cx 需求，不承诺旧接口等价。

| 原入口 | cx 替代 | 覆盖 | 未覆盖或不承诺 |
| --- | --- | --- | --- |
| `affected` | `tools/affected.cx` | 由路径保守选检查 | 无旧批次登记/驻留选择或模型输入闭包 |
| `ape-pack` | `tools/ape-pack.cx` | 构建 cx APE 容器 | 旧权重材料和原仓发布收据 |
| `build-cxcc-ape` | `tools/build-cxcc-ape.cx` | 构造 cxcc APE | 旧链根身份和原仓发布阶段 |
| `build-cxcc-host` | `tools/build-cxcc-host.cx` | cxcc 宿主构造 | 旧宿主阶段和候选收据 |
| `clang_cx` | `tools/clang_cx.cx` | Clang 宿主桥 | 原仓同名入口的预制构造和调用兼容 |
| `gcc_cx` | `tools/gcc_cx.cx` | GCC 宿主桥 | 原仓工具链及旧构造约定 |
| `cxcc` | `tools/cxcc.cx` | cx 仓宿主编译入口 | 旧 runner、旧根与产物约定 |
| `cxproc` | `tools/cxproc.cx` | cx 的进程入口 | 不承诺旧 CLI、宿主 ABI 或收据字节相同 |
| `prepush` | `tools/prepush-gates.cx` | 按 cx 门表运行 CI/本地检查 | 不执行 unisacc 批次或冻结政策 |
| `std-materialize` | `tools/cx-pkgs-lock.cx` | 解析及校验外部 cx-pkgs 锁 | 不负责从旧 pin 拉取/落盘镜像，锁不是安装器 |
| `pp-differential` | `tools/check-pp-oracle.cx` | 对拍已导入预处理用例及基线 | 未导入语料、旧 oracle 模式及参数 |
| `post-publish-check` | `tools/verify-public-release.cx` | 验发布资产、摘要、版本及阶段验收 | unisacc 资产集合及旧发布链证据 |
| `install-ape` | `tools/post-release.cx` | 安装所验 cx 发布并切换默认入口 | 旧安装收据、旧产品身份和版本迁移约定 |
| `mutation-gate` | `tools/check-mutation.cx` | 定义目录中的单点变异重构及 oracle | 任意作者补丁自动建变异、旧开发批次 |
| `ext-package-pin` | `tools/cx-pkgs-lock.cx` | 查验固定 checkout 与锁身份 | 不更新旧包 pin/文件集或原仓私有物化 |
| `libc99posix-audit` | `tools/check-posix-features.cx` | 校验 cx POSIX 状态表 | 不重跑原仓 libc 抓取/逐符号审计；状态表不是执行证据 |
| `perf-baseline` | `tools/scoreboard.cx` | 按 cx 契约测已安装工具并报告缺项 | 不迁旧候选基线、测点及材料缓存 |


## 逐路径判定

| 路径 | 分类 | 迁移依赖、替代项或不迁原因 |
| --- | --- | --- |
| `tools/a12-cycle.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/abab-bench.cx` | DROP | D06 专项测量或实验 |
| `tools/abidispatch-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/affected-drain.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/affected-model-inputs.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/affected.cx` | SUPERSEDED | `tools/affected.cx` |
| `tools/all-waves.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ape-pack.cx` | SUPERSEDED | `tools/ape-pack.cx` |
| `tools/archive-ar-cases.cx` | DROP | D01 旧服务与调度 |
| `tools/archive-candidates.cx` | DROP | D01 旧服务与调度 |
| `tools/archive-entry-probe.cx` | DROP | D06 专项测量或实验 |
| `tools/archive-move.cx` | DROP | D01 旧服务与调度 |
| `tools/archive-mv.cx` | DROP | D01 旧服务与调度 |
| `tools/archive-refs-exempt.cx` | DROP | D01 旧服务与调度 |
| `tools/arity-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/arm-encoder-record-origin.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/asm-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/asm-source.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/audit-package-payload.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/auto-continue.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/axis-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/batch-cost.cx` | DROP | D01 旧服务与调度 |
| `tools/batch-domains-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/batch-packages-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/batch-times.cx` | DROP | D01 旧服务与调度 |
| `tools/batch-timing.cx` | DROP | D06 专项测量或实验 |
| `tools/bench-refusal.cx` | DROP | D06 专项测量或实验 |
| `tools/bg-candidate.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/bound-headroom.cx` | MIGRATE | `cxlib.chaincall` |
| `tools/brief-lint.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/build-cxcc-ape.cx` | SUPERSEDED | `tools/build-cxcc-ape.cx` |
| `tools/build-cxcc-host.cx` | SUPERSEDED | `tools/build-cxcc-host.cx` |
| `tools/build-objs-from-tree.cx` | DROP | D07 旧工具链与运行时 |
| `tools/bump.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/c-negative.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cache-prune.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cache-retain.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/candidate-chain.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/candidate-evidence.cx` | DROP | D01 旧服务与调度 |
| `tools/cap-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/cap-probe.cx` | DROP | D06 专项测量或实验 |
| `tools/carried-header-export.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cell-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/census.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/chain-argv-check.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-disk-ledger.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-facts-gen.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-gen1-smoke.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-pace.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-phase-need-gen.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-phases-gen.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-precheck.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-preflight.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-ready.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-run.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-smoke.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-step.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-tplsha.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-verdict.cx` | DROP | D03 旧构造与发布线 |
| `tools/chain-watch.cx` | DROP | D03 旧构造与发布线 |
| `tools/chrome_dom.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ci-candidate-check.cx` | DROP | D03 旧构造与发布线 |
| `tools/ci-collect.cx` | DROP | D03 旧构造与发布线 |
| `tools/ci-early.cx` | DROP | D03 旧构造与发布线 |
| `tools/ci-verdict.cx` | DROP | D03 旧构造与发布线 |
| `tools/clang_cx.cx` | SUPERSEDED | `tools/clang_cx.cx` |
| `tools/classic18-private-evidence.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/classic18-product-nets.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/clock-targets-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/closure-obj.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/code-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/codemap.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/coldcompile.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/com-tree.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/commit-blob.cx` | DROP | D01 旧服务与调度 |
| `tools/commit-msg.cx` | DROP | D01 旧服务与调度 |
| `tools/commit-own.cx` | MIGRATE | `dv.ownernorm`, `cxlib.trailer`, `cxlib.commitpaths`, `cxlib.sessionroot`, `cxlib.commandlimits`, `dv.procid` |
| `tools/contact-age.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/core-abi-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-closure.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-libc-map.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-run-diff-cx.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-run-diff-kernel.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-run-ext-kernel.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-transition-profile.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core-transition-shapes.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/core_run_spec.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cpu-meter.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/csih-ape.cx` | DROP | D02 应用素材 |
| `tools/csv2tsv.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/ctestsuite.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cx-dev.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-doc.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-driver-build.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-driver.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-flatten.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-library-build.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-lint.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/cx-own.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-phase.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-pipeline.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-runtime.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx-workspace.cx` | DROP | D01 旧服务与调度 |
| `tools/cx0-bundle.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx0-diff.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx0-extract.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx0.cx` | DROP | D07 旧工具链与运行时 |
| `tools/cx0/bundle.cx` | DROP | D10 子目录实现或夹具 |
| `tools/cx0/plan.cx` | DROP | D10 子目录实现或夹具 |
| `tools/cxcc.cx` | SUPERSEDED | `tools/cxcc.cx` |
| `tools/cxlib/adoptedsnapshot.cx` | DROP | D09 私有模块 |
| `tools/cxlib/allsession.cx` | DROP | D09 私有模块 |
| `tools/cxlib/appendmerge.cx` | DROP | D09 私有模块 |
| `tools/cxlib/archiveidentity.cx` | DROP | D09 私有模块 |
| `tools/cxlib/awpath.cx` | DROP | D09 私有模块 |
| `tools/cxlib/batchcontract.cx` | DROP | D09 私有模块 |
| `tools/cxlib/batchdomain.cx` | DROP | D09 私有模块 |
| `tools/cxlib/boundenv.cx` | DROP | D09 私有模块 |
| `tools/cxlib/bounduse.cx` | DROP | D09 私有模块 |
| `tools/cxlib/bpidecl.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chainargv.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chaincall.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chainfacts.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chainroot.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chainrunproc.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chainsnaplock.cx` | DROP | D09 私有模块 |
| `tools/cxlib/chkhelp.cx` | DROP | D09 私有模块 |
| `tools/cxlib/ckassert.cx` | DROP | D09 私有模块 |
| `tools/cxlib/ckreceipt.cx` | DROP | D09 私有模块 |
| `tools/cxlib/ckrun.cx` | DROP | D09 私有模块 |
| `tools/cxlib/codec.cx` | DROP | D09 私有模块 |
| `tools/cxlib/commandlimits.cx` | DROP | D09 私有模块 |
| `tools/cxlib/commitpaths.cx` | DROP | D09 私有模块 |
| `tools/cxlib/corecompat.cx` | DROP | D09 私有模块 |
| `tools/cxlib/cscan.cx` | DROP | D09 私有模块 |
| `tools/cxlib/cxroot.cx` | DROP | D09 私有模块 |
| `tools/cxlib/delta.cx` | DROP | D09 私有模块 |
| `tools/cxlib/devsearch.cx` | DROP | D09 私有模块 |
| `tools/cxlib/devtask.cx` | DROP | D09 私有模块 |
| `tools/cxlib/die.cx` | DROP | D09 私有模块 |
| `tools/cxlib/dirtywatch.cx` | DROP | D09 私有模块 |
| `tools/cxlib/doclink.cx` | DROP | D09 私有模块 |
| `tools/cxlib/docslice.cx` | DROP | D09 私有模块 |
| `tools/cxlib/doctok.cx` | DROP | D09 私有模块 |
| `tools/cxlib/e2steps.cx` | DROP | D09 私有模块 |
| `tools/cxlib/e2stream.cx` | DROP | D09 私有模块 |
| `tools/cxlib/elfkernel.cx` | DROP | D09 私有模块 |
| `tools/cxlib/envcompat.cx` | DROP | D09 私有模块 |
| `tools/cxlib/envreads.cx` | DROP | D09 私有模块 |
| `tools/cxlib/evtmp.cx` | DROP | D09 私有模块 |
| `tools/cxlib/exitclass.cx` | DROP | D09 私有模块 |
| `tools/cxlib/extpin.cx` | DROP | D09 私有模块 |
| `tools/cxlib/extpinlayout.cx` | DROP | D09 私有模块 |
| `tools/cxlib/faultinj.cx` | DROP | D09 私有模块 |
| `tools/cxlib/flowadmit.cx` | DROP | D09 私有模块 |
| `tools/cxlib/flowargcodec.cx` | DROP | D09 私有模块 |
| `tools/cxlib/flowdoc.cx` | DROP | D09 私有模块 |
| `tools/cxlib/flowexec.cx` | DROP | D09 私有模块 |
| `tools/cxlib/flowfile.cx` | DROP | D09 私有模块 |
| `tools/cxlib/flowrunbase.cx` | DROP | D09 私有模块 |
| `tools/cxlib/fnkit.cx` | DROP | D09 私有模块 |
| `tools/cxlib/freezearmed.cx` | DROP | D09 私有模块 |
| `tools/cxlib/genkit.cx` | DROP | D09 私有模块 |
| `tools/cxlib/gitenv.cx` | DROP | D09 私有模块 |
| `tools/cxlib/gitsync.cx` | DROP | D09 私有模块 |
| `tools/cxlib/globspan.cx` | DROP | D09 私有模块 |
| `tools/cxlib/harnessenv.cx` | DROP | D09 私有模块 |
| `tools/cxlib/homepaths.cx` | DROP | D09 私有模块 |
| `tools/cxlib/hostcheck.cx` | DROP | D09 私有模块 |
| `tools/cxlib/jobrec.cx` | DROP | D09 私有模块 |
| `tools/cxlib/kernelcontext.cx` | DROP | D09 私有模块 |
| `tools/cxlib/kernelinputs.cx` | DROP | D09 私有模块 |
| `tools/cxlib/kernelsha.cx` | DROP | D09 私有模块 |
| `tools/cxlib/lebytes.cx` | DROP | D09 私有模块 |
| `tools/cxlib/libneedheaders.cx` | DROP | D09 私有模块 |
| `tools/cxlib/limits.cx` | DROP | D09 私有模块 |
| `tools/cxlib/loadavg.cx` | DROP | D09 私有模块 |
| `tools/cxlib/loadernets.cx` | DROP | D09 私有模块 |
| `tools/cxlib/materialconsumers.cx` | DROP | D09 私有模块 |
| `tools/cxlib/mergebranch.cx` | DROP | D09 私有模块 |
| `tools/cxlib/mixedprofiles.cx` | DROP | D09 私有模块 |
| `tools/cxlib/modroot.cx` | DROP | D09 私有模块 |
| `tools/cxlib/muthelp.cx` | DROP | D09 私有模块 |
| `tools/cxlib/mvtree.cx` | DROP | D09 私有模块 |
| `tools/cxlib/nativeshared.cx` | DROP | D09 私有模块 |
| `tools/cxlib/netpack.cx` | DROP | D09 私有模块 |
| `tools/cxlib/netwire.cx` | DROP | D09 私有模块 |
| `tools/cxlib/nninputs.cx` | DROP | D09 私有模块 |
| `tools/cxlib/nphas.cx` | DROP | D09 私有模块 |
| `tools/cxlib/outfmt.cx` | DROP | D09 私有模块 |
| `tools/cxlib/packagefooter.cx` | DROP | D09 私有模块 |
| `tools/cxlib/perfev.cx` | DROP | D09 私有模块 |
| `tools/cxlib/pik1.cx` | DROP | D09 私有模块 |
| `tools/cxlib/platformscope.cx` | DROP | D09 私有模块 |
| `tools/cxlib/pragmaword.cx` | DROP | D09 私有模块 |
| `tools/cxlib/prerunresume.cx` | DROP | D09 私有模块 |
| `tools/cxlib/pretimes.cx` | DROP | D09 私有模块 |
| `tools/cxlib/privrepo.cx` | DROP | D09 私有模块 |
| `tools/cxlib/procrun.cx` | DROP | D09 私有模块 |
| `tools/cxlib/productpkg.cx` | DROP | D09 私有模块 |
| `tools/cxlib/projectroot.cx` | DROP | D09 私有模块 |
| `tools/cxlib/pytempfile.cx` | DROP | D09 私有模块 |
| `tools/cxlib/receipt.cx` | DROP | D09 私有模块 |
| `tools/cxlib/rechunk.cx` | DROP | D09 私有模块 |
| `tools/cxlib/releasecandidate.cx` | DROP | D09 私有模块 |
| `tools/cxlib/releaseexec.cx` | DROP | D09 私有模块 |
| `tools/cxlib/releaseoneshotpack.cx` | DROP | D09 私有模块 |
| `tools/cxlib/releaseprepare.cx` | DROP | D09 私有模块 |
| `tools/cxlib/releaseseq.cx` | DROP | D09 私有模块 |
| `tools/cxlib/releaseversion.cx` | DROP | D09 私有模块 |
| `tools/cxlib/relload.cx` | DROP | D09 私有模块 |
| `tools/cxlib/relscan.cx` | DROP | D09 私有模块 |
| `tools/cxlib/relsha.cx` | DROP | D09 私有模块 |
| `tools/cxlib/relstore.cx` | DROP | D09 私有模块 |
| `tools/cxlib/repoidentity.cx` | DROP | D09 私有模块 |
| `tools/cxlib/resolver.cx` | DROP | D09 私有模块 |
| `tools/cxlib/reviewtree.cx` | DROP | D09 私有模块 |
| `tools/cxlib/revinput.cx` | DROP | D09 私有模块 |
| `tools/cxlib/richain.cx` | DROP | D09 私有模块 |
| `tools/cxlib/riflowmaterial.cx` | DROP | D09 私有模块 |
| `tools/cxlib/runneridentity.cx` | DROP | D09 私有模块 |
| `tools/cxlib/runnerprep.cx` | DROP | D09 私有模块 |
| `tools/cxlib/runtimecopy.cx` | DROP | D09 私有模块 |
| `tools/cxlib/s9families.cx` | DROP | D09 私有模块 |
| `tools/cxlib/s9map.cx` | DROP | D09 私有模块 |
| `tools/cxlib/s9sched.cx` | DROP | D09 私有模块 |
| `tools/cxlib/sessionroot.cx` | DROP | D09 私有模块 |
| `tools/cxlib/shamemo.cx` | DROP | D09 私有模块 |
| `tools/cxlib/snapmanifest.cx` | DROP | D09 私有模块 |
| `tools/cxlib/sourcepackage.cx` | DROP | D09 私有模块 |
| `tools/cxlib/stdview.cx` | DROP | D09 私有模块 |
| `tools/cxlib/streampack.cx` | DROP | D09 私有模块 |
| `tools/cxlib/surf.cx` | DROP | D09 私有模块 |
| `tools/cxlib/surfline.cx` | DROP | D09 私有模块 |
| `tools/cxlib/tapeasmffi.cx` | DROP | D09 私有模块 |
| `tools/cxlib/tapesidecar.cx` | DROP | D09 私有模块 |
| `tools/cxlib/testplan.cx` | DROP | D09 私有模块 |
| `tools/cxlib/tierruntime.cx` | DROP | D09 私有模块 |
| `tools/cxlib/tlibpkg.cx` | DROP | D09 私有模块 |
| `tools/cxlib/toolprep.cx` | DROP | D09 私有模块 |
| `tools/cxlib/toolselfpath.cx` | DROP | D09 私有模块 |
| `tools/cxlib/toolsloc.cx` | DROP | D09 私有模块 |
| `tools/cxlib/trailer.cx` | DROP | D09 私有模块 |
| `tools/cxlib/u8cut.cx` | DROP | D09 私有模块 |
| `tools/cxlib/uxeimage.cx` | DROP | D09 私有模块 |
| `tools/cxlib/verdict.cx` | DROP | D09 私有模块 |
| `tools/cxlib/versiongates.cx` | DROP | D09 私有模块 |
| `tools/cxlib/watchbundle.cx` | DROP | D09 私有模块 |
| `tools/cxlib/wholefrontmerge.cx` | DROP | D09 私有模块 |
| `tools/cxm-syms-headroom.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cxpack-candidate-check.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cxpack-read-failures.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cxpack-source-delta.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/cxproc.cx` | SUPERSEDED | `tools/cxproc.cx` |
| `tools/daily-ready.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/day-metrics.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/dcheck.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/decide-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/declared-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/declname-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/decode-sbout.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/deferred-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/dep-split-probe.cx` | DROP | D06 专项测量或实验 |
| `tools/derive-flow.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/derive.cx` | MIGRATE | `cxlib.globspan`, `cxlib.runnerprep` |
| `tools/derived-query.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/dev-lane.cx` | DROP | D01 旧服务与调度 |
| `tools/dev-product.cx` | DROP | D01 旧服务与调度 |
| `tools/dev-run.cx` | DROP | D01 旧服务与调度 |
| `tools/devbatch-launcher-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/devbatch.cx` | DROP | D01 旧服务与调度 |
| `tools/devfast-launch.cx` | DROP | D01 旧服务与调度 |
| `tools/devfast.cx` | DROP | D01 旧服务与调度 |
| `tools/devsvc-budget.cx` | DROP | D01 旧服务与调度 |
| `tools/devsvc-core.cx` | DROP | D01 旧服务与调度 |
| `tools/devsvc-review.cx` | DROP | D01 旧服务与调度 |
| `tools/devsvc-train.cx` | DROP | D01 旧服务与调度 |
| `tools/devsvc-usage.cx` | DROP | D01 旧服务与调度 |
| `tools/devsvc.cx` | DROP | D01 旧服务与调度 |
| `tools/devtask.cx` | DROP | D01 旧服务与调度 |
| `tools/diag-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/disk-roots.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/doc-links-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/doc-links.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/dock-map.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/docslice-dump.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/domain.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/driver-diagnostics.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/driverdiag-candidate-check.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/dup-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/dup-signature.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/dv/deferredretire.cx` | DROP | D09 私有模块 |
| `tools/dv/dvbase.cx` | DROP | D09 私有模块 |
| `tools/dv/dvbranch.cx` | DROP | D09 私有模块 |
| `tools/dv/dvbwatch.cx` | DROP | D09 私有模块 |
| `tools/dv/dvdq.cx` | DROP | D09 私有模块 |
| `tools/dv/dvfbuild.cx` | DROP | D09 私有模块 |
| `tools/dv/dvfenv.cx` | DROP | D09 私有模块 |
| `tools/dv/dvffmt.cx` | DROP | D09 私有模块 |
| `tools/dv/dvflink.cx` | DROP | D09 私有模块 |
| `tools/dv/dvfplan.cx` | DROP | D09 私有模块 |
| `tools/dv/dvfsh.cx` | DROP | D09 私有模块 |
| `tools/dv/dvmg.cx` | DROP | D09 私有模块 |
| `tools/dv/nativestat.cx` | DROP | D09 私有模块 |
| `tools/dv/ownernorm.cx` | DROP | D09 私有模块 |
| `tools/dv/prerunsamplercheck.cx` | DROP | D09 私有模块 |
| `tools/dv/procid.cx` | DROP | D09 私有模块 |
| `tools/dv/relmem.cx` | DROP | D09 私有模块 |
| `tools/dv/timing.cx` | DROP | D09 私有模块 |
| `tools/dv/worktreeadopt.cx` | DROP | D09 私有模块 |
| `tools/dvfile.cx` | DROP | D01 旧服务与调度 |
| `tools/dvgitx.cx` | DROP | D01 旧服务与调度 |
| `tools/dvledger.cx` | DROP | D01 旧服务与调度 |
| `tools/dvqualify.cx` | DROP | D01 旧服务与调度 |
| `tools/dvreact.cx` | DROP | D01 旧服务与调度 |
| `tools/dvreport.cx` | DROP | D01 旧服务与调度 |
| `tools/dvshadow.cx` | DROP | D01 旧服务与调度 |
| `tools/dvtiming.cx` | DROP | D06 专项测量或实验 |
| `tools/e2-evidence-receipt.cx` | DROP | D01 旧服务与调度 |
| `tools/e2stream-child.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/e3cache-growth-measure.cx` | DROP | D06 专项测量或实验 |
| `tools/edit-span.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/elf-secdiff.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/encoder-record-origin.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/end-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/enosys-sites.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/entry-build.cx` | DROP | D07 旧工具链与运行时 |
| `tools/entry-link-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/envtwin.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/evidence-archive.cx` | DROP | D01 旧服务与调度 |
| `tools/evidence-bundle.cx` | DROP | D01 旧服务与调度 |
| `tools/evidence-cover.cx` | DROP | D01 旧服务与调度 |
| `tools/evidence-identity.cx` | DROP | D01 旧服务与调度 |
| `tools/executor-selection-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/exitclass-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/ext-manifest-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/ext-package-pin.cx` | SUPERSEDED | `tools/cx-pkgs-lock.cx` |
| `tools/extpin-staged.cx` | DROP | D07 旧工具链与运行时 |
| `tools/extract-p3-models.cx` | DROP | D07 旧工具链与运行时 |
| `tools/facts-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/fan.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ffislotlink.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/fifo-candidate-check.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/fixedpoint-evidence.cx` | DROP | D01 旧服务与调度 |
| `tools/fixedpoint-sample.cx` | DROP | D06 专项测量或实验 |
| `tools/fixture-gate-tool.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/flow-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/flow.cx` | DROP | D01 旧服务与调度 |
| `tools/flowrun.cx` | DROP | D01 旧服务与调度 |
| `tools/flowsh.cx` | DROP | D01 旧服务与调度 |
| `tools/fnfuzz.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/fnmutate.cx` | DROP | D06 专项测量或实验 |
| `tools/fnobjcmp.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/fnsplit.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/forecast-tier-runtime.cx` | DROP | D07 旧工具链与运行时 |
| `tools/format-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/formats-elf-text.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/formats-macho-pe.cx` | MIGRATE | `cxlib.netpack` |
| `tools/freeze-broadcast.cx` | DROP | D03 旧构造与发布线 |
| `tools/freeze-cut.cx` | DROP | D03 旧构造与发布线 |
| `tools/freeze-day.cx` | DROP | D03 旧构造与发布线 |
| `tools/freeze-disk-column.cx` | DROP | D03 旧构造与发布线 |
| `tools/freeze-gate.cx` | DROP | D03 旧构造与发布线 |
| `tools/freeze-plan.cx` | DROP | D03 旧构造与发布线 |
| `tools/freeze-readiness.cx` | DROP | D03 旧构造与发布线 |
| `tools/func-callgraph.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/g2-budget-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gcc_cx.cx` | SUPERSEDED | `tools/gcc_cx.cx` |
| `tools/gen-all-check.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-asset-png.cx` | DROP | D02 应用素材 |
| `tools/gen-d1-airframe.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-d3-masonry.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-ffi-bridge.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-font.cx` | DROP | D02 应用素材 |
| `tools/gen-g4-let-b64.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-gpu-store-v3.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-header-idents.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-model-decode-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/gen-s0-assets.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-bow.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-cloud.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-lily.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-look.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-lotus.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-profile.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-reed.cx` | DROP | D02 应用素材 |
| `tools/gen-s0-water-fx.cx` | DROP | D02 应用素材 |
| `tools/gen-tier0-prelude.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/gen-uxe-pages.cx` | DROP | D02 应用素材 |
| `tools/generator-json-compare.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/gh-record.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/gitsync-run.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/gold-partition-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/gold-table.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/goldname-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/graph-check.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/group-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/guard-hook.cx` | MIGRATE | `dv.ownernorm`, `cxlib.releaseseq` |
| `tools/handoff-check.cx` | DROP | D01 旧服务与调度 |
| `tools/handwritten-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/hdr-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/hook-nopkill.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/hook-prose.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/host-toolchain.cx` | DROP | D07 旧工具链与运行时 |
| `tools/hostseed-step-nativefirst.cx` | DROP | D07 旧工具链与运行时 |
| `tools/hostseed-step.cx` | DROP | D07 旧工具链与运行时 |
| `tools/identity-derive.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/identity-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/iface-hash.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/image-contrib.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/image-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/inc-abspath-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/install-ape.cx` | SUPERSEDED | `tools/post-release.cx` |
| `tools/install-fixes/dedupe/main.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/dedupe/sub/ma.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/dupmod/lib.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/dupmod/main.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/iproto/main.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/iproto/mid.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/iproto/user.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/main.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/main48.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/main49.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u1.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u10.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u11.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u12.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u13.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u14.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u15.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u16.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u17.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u18.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u19.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u2.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u20.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u21.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u22.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u23.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u24.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u25.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u26.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u27.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u28.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u29.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u3.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u30.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u31.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u32.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u33.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u34.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u35.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u36.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u37.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u38.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u39.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u4.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u40.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u41.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u42.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u43.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u44.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u45.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u46.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u47.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u48.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u49.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u5.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u6.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u7.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u8.cx` | DROP | D10 子目录实现或夹具 |
| `tools/install-fixes/uses48/u9.cx` | DROP | D10 子目录实现或夹具 |
| `tools/integrate-patch.cx` | DROP | D01 旧服务与调度 |
| `tools/interface-digest.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/isolated-stream.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/isolated-streams-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/k2-caps-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/kernel-build.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/kernel-emit.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/kernel-link.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/kernel-route.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/known-red.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/lab-loader/boot-head.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/boot-native.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/decode-once.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/extx/deflate.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/net-check.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/p3-swap.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/template.cx` | DROP | D10 子目录实现或夹具 |
| `tools/lab-loader/utf8-gen.cx` | DROP | D10 子目录实现或夹具 |
| `tools/land-patch.cx` | DROP | D01 旧服务与调度 |
| `tools/lane-inputs-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/layer-api.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/layout-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/ledger-add.cx` | DROP | D01 旧服务与调度 |
| `tools/ledger-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/level-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/lex-attr-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/libc-decl-scan.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/libc99posix-audit.cx` | SUPERSEDED | `tools/check-posix-features.cx` |
| `tools/libc99posix-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/libneed-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/libneed-native-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/libneed-native-profile.cx` | DROP | D06 专项测量或实验 |
| `tools/limit-family.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/limits-audit.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/limits-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/link-container-cases.cx` | DROP | D07 旧工具链与运行时 |
| `tools/link-edge-cases.cx` | DROP | D07 旧工具链与运行时 |
| `tools/link-malformed-input.cx` | DROP | D07 旧工具链与运行时 |
| `tools/link-source-delta.cx` | DROP | D07 旧工具链与运行时 |
| `tools/link-undefined-function.cx` | DROP | D07 旧工具链与运行时 |
| `tools/links-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/lit-const.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/logic-distribution.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/lower-row-origin.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/macos-signing.cx` | DROP | D03 旧构造与发布线 |
| `tools/manifest-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/materials-path-gate.cx` | DROP | D07 旧工具链与运行时 |
| `tools/materials-prepare.cx` | DROP | D07 旧工具链与运行时 |
| `tools/matrix-flip-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/matrix-stale.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/matrix-waive.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/measure-u14-host-cost.cx` | DROP | D06 专项测量或实验 |
| `tools/memlayout-golden-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/merge-version.cx` | DROP | D03 旧构造与发布线 |
| `tools/migrate-build-record.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/migrate-unit.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/migration-admission-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/missing-refs.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/model-decode-sha.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/model-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/model-program-census.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/module-byte-map.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/mutate-devfast.cx` | DROP | D06 专项测量或实验 |
| `tools/mutation-gate.cx` | SUPERSEDED | `tools/check-mutation.cx` |
| `tools/native-ci.cx` | DROP | D07 旧工具链与运行时 |
| `tools/native-count.cx` | DROP | D07 旧工具链与运行时 |
| `tools/native-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/native-guards-ref.cx` | DROP | D07 旧工具链与运行时 |
| `tools/native-guards-run.cx` | DROP | D07 旧工具链与运行时 |
| `tools/native-inc.cx` | DROP | D07 旧工具链与运行时 |
| `tools/native-mutate.cx` | DROP | D06 专项测量或实验 |
| `tools/native-profile.cx` | DROP | D06 专项测量或实验 |
| `tools/net-build-profile.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-built-private.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-deps.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-digest.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-dump.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-health.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-incremental-rehearsal.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/net-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/netrt-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/newcx-check.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/nn-inputs-compare.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/nn-mig-ratchet.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/nn-oracle.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/no-home-path.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/notcovered-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/notes-evidence.cx` | DROP | D01 旧服务与调度 |
| `tools/notes-fill.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/npfault-hang.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/o1-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/o2-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/object-ld-cases.cx` | DROP | D07 旧工具链与运行时 |
| `tools/object-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/object-source-replay.cx` | DROP | D07 旧工具链与运行时 |
| `tools/objsweep.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/observe-agents.cx` | DROP | D01 旧服务与调度 |
| `tools/official-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/old-product-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/old-product.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/on-change.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/opinfo-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/opt-corpus-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/opt-frame4-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/opt-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/osx-chain.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/osx-lane.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/osx-launch-profile.cx` | DROP | D06 专项测量或实验 |
| `tools/osx-sentinel.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/out-gc.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/outfmt.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/own-diff.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/own-flow.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/p1-baseline.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/p3-explode.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/p3-implode.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/p3-member-consume.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/p3-nn-asm-provenance.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/p4-embed.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/pack-srcdir.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/package-refresh.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/pair-o.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/patch-preflight.cx` | DROP | D01 旧服务与调度 |
| `tools/pe-wrapper-map.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/peep-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/perf-baseline.cx` | SUPERSEDED | `tools/scoreboard.cx` |
| `tools/perf-gate.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/perf-hot.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/phase-budget.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/phase-graph.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/phase-times-calc.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/pins-reanchor.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/plain-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/posix-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/post-publish-check.cx` | SUPERSEDED | `tools/verify-public-release.cx` |
| `tools/pp-differential.cx` | SUPERSEDED | `tools/check-pp-oracle.cx` |
| `tools/pp-equiv.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/pp-gold-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/pp-negative.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/practice-build.cx` | DROP | D02 应用素材 |
| `tools/practice-grow-perf.cx` | DROP | D02 应用素材 |
| `tools/practice-grow.cx` | DROP | D02 应用素材 |
| `tools/practice-vec.cx` | DROP | D02 应用素材 |
| `tools/pragma-respell.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/prechain-gate.cx` | DROP | D03 旧构造与发布线 |
| `tools/precommit-flow.cx` | DROP | D01 旧服务与调度 |
| `tools/precommit-preview.cx` | DROP | D01 旧服务与调度 |
| `tools/precommit.cx` | DROP | D01 旧服务与调度 |
| `tools/predef-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/preflight.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/prefreeze-qual.cx` | DROP | D03 旧构造与发布线 |
| `tools/prefreeze-stop-audit.cx` | DROP | D03 旧构造与发布线 |
| `tools/premerge-selfcheck.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/premerge-union.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/prepush.cx` | SUPERSEDED | `tools/prepush-gates.cx` |
| `tools/prerun-drive.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-inputs.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-kernels-prep.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-par-exp.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-prewarm-plan.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-prewarm.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-reds.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-run.cx` | DROP | D03 旧构造与发布线 |
| `tools/prerun-watch.cx` | DROP | D03 旧构造与发布线 |
| `tools/priv-relink.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/privtree.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/procguard.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/product-links.cx` | DROP | D07 旧工具链与运行时 |
| `tools/product-map-query.cx` | DROP | D07 旧工具链与运行时 |
| `tools/product-map.cx` | DROP | D07 旧工具链与运行时 |
| `tools/properties-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/prune-cases-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/prune-identity.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/prune-library-cases.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/prune-route-placement.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/push-replay.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/r2-bound.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/random-expr.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ratchet-read-audit.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ratchets.cx` | MIGRATE | `cxlib.outfmt` |
| `tools/read-all.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/real-input-check.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/realprog-fetch.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/redfirst.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ref-job-paths.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ref-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/refactor.cx` | MIGRATE | `cxlib.cxroot`, `cxlib.pragmaword` |
| `tools/refimage.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/refusals-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/refworkspace.cx` | DROP | D01 旧服务与调度 |
| `tools/reg-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/reg-manifest.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/register-fixture-slow.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/register-fixture.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/register.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/registry-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/rel.cx` | DROP | D01 旧服务与调度 |
| `tools/release-ape.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-board.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-body-diff.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-build.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-cache-retain.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-chain.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-decide.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-dispatch.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-exec.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-flow.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-guard.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-inputs.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-keepalive.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-layout.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-members.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-notes-preflight.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-oneshot.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-packcheck.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-post.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-prep.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-rearm.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-run.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-state.cx` | DROP | D03 旧构造与发布线 |
| `tools/release-sweep.cx` | DROP | D03 旧构造与发布线 |
| `tools/repo-identity-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/report-verify.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/reserved-names.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/rest-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/retcheck.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/review-ready.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ri-chain-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/ri-flow-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/ri-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/root-canon.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/root-current.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/root-independent.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/route-facts.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/route-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/rt-linkage.cx` | DROP | D07 旧工具链与运行时 |
| `tools/rt-shared-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/rule-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/run-startup-bench.cx` | DROP | D06 专项测量或实验 |
| `tools/run-uxe-regress.cx` | DROP | D02 应用素材 |
| `tools/run-watchdog-bench.cx` | DROP | D06 专项测量或实验 |
| `tools/runbench.cx` | DROP | D06 专项测量或实验 |
| `tools/runtime-budget-cases.cx` | DROP | D07 旧工具链与运行时 |
| `tools/s8c-bind.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/s9-daily-flow.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-native.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-nightly-run.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-nightly.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-p3-pins.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-profile.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-root.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-shards-flow.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-shards.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-triage.cx` | DROP | D03 旧构造与发布线 |
| `tools/s9-verdict.cx` | DROP | D03 旧构造与发布线 |
| `tools/safedel.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/scratch.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/script-bench.cx` | DROP | D06 专项测量或实验 |
| `tools/scrub-home-paths.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/seal-precheck.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/select-commit-tier.cx` | DROP | D01 旧服务与调度 |
| `tools/session-mirror.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/signal-targets-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/sim.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/sixtarget-precompile.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/slice-audit.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-freeze.cx` | DROP | D03 旧构造与发布线 |
| `tools/slice-golden-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-inventory.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-migrate-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-migrate.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-migration-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-native-verify.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/slice-r1.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/snap-residue.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/snap-tool-drift.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/snapshot-run.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/source-job-verify.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/source-job-wave.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/source-model-compare.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/source-origin-verify.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/source-package-adopt.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/source-package-pack.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/source-package.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/sourceflat.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/span-manifests.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/speed-ledger.cx` | DROP | D01 旧服务与调度 |
| `tools/speed-probe.cx` | DROP | D06 专项测量或实验 |
| `tools/st-gap-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/stable-eval.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/stable-gaps.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/stages-regen.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/stale.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/state-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/status.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/std-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/std-materialize.cx` | SUPERSEDED | `tools/cx-pkgs-lock.cx` |
| `tools/std-surface-v2.cx` | DROP | D07 旧工具链与运行时 |
| `tools/storage-report.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/storage-retain.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/stray-link-watch.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/stream-e3-cases-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-e3-gold-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-e3-ref-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-e3-scope-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-e3-unmap-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-io-cases-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-model-identity.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-pack.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/stream-semantics.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/streamrt-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/streams-e1-frame.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/streams-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/struct-member-capacity.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/submit-patch.cx` | DROP | D01 旧服务与调度 |
| `tools/surf-probe.cx` | DROP | D06 专项测量或实验 |
| `tools/surf-verify.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/surface-doc-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/surface-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/sweep-plan.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/symindex.cx` | MIGRATE | `cxlib.cxroot`, `cxlib.pragmaword` |
| `tools/symindex/fixture/ext/caller.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/ext/lib.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/facts.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/proto/direct.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/proto/hostonly.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/proto/lib.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/proto/mid.cx` | DROP | D10 子目录实现或夹具 |
| `tools/symindex/fixture/proto/user.cx` | DROP | D10 子目录实现或夹具 |
| `tools/syscall-literal.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/t0-l0lib.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/t0-pp.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/t0-prelude-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/table-cover.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/table-kernel-export.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/table-lint.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/tables-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/tape-fallthrough-cases.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape-gap.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/tape-host-shapes.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape-origin.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape-sidecar-build.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape-so-corrupt.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape-tldce-shard.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape-units-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tape/tapecall.cx` | DROP | D10 子目录实现或夹具 |
| `tools/tape/tapeslice_contract.cx` | DROP | D10 子目录实现或夹具 |
| `tools/tapebin-roundtrip.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tapelink-candidate-check.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tapelink-proto.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tapemode-run.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tapepack.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tapeshape-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/tapeslice-gen.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/target-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/team-pulse.cx` | DROP | D01 旧服务与调度 |
| `tools/test-loader.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/tier-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/tier0-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/tlib-admit.cx` | DROP | D07 旧工具链与运行时 |
| `tools/tlib-assert-bag.cx` | DROP | D07 旧工具链与运行时 |
| `tools/tlib-cover.cx` | DROP | D07 旧工具链与运行时 |
| `tools/tlib.cx` | DROP | D07 旧工具链与运行时 |
| `tools/tls13-get.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/tool-index.cx` | MIGRATE | `cxlib.awpath`, `cxlib.genkit`, `cxlib.testplan` |
| `tools/tool-inventory.cx` | MIGRATE | 无 cxlib/dv 直接依赖 |
| `tools/tools-report.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/train-disk-estimate.cx` | DROP | D03 旧构造与发布线 |
| `tools/train-tool-modes.cx` | DROP | D03 旧构造与发布线 |
| `tools/trainjob.cx` | DROP | D03 旧构造与发布线 |
| `tools/tsv-lint.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/uaf-census.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/ucn-identity-tables.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/ucn-pp-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/ucn-table.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/uninit-scan.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/unit-e2-compare.cx` | DROP | D07 旧工具链与运行时 |
| `tools/units-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/units-prepare.cx` | DROP | D07 旧工具链与运行时 |
| `tools/units-stage-check.cx` | DROP | D07 旧工具链与运行时 |
| `tools/use-path.cx` | MIGRATE | `cxlib.pragmaword` |
| `tools/uxe-points-proj.cx` | DROP | D02 应用素材 |
| `tools/uxe-sped-stat.cx` | DROP | D02 应用素材 |
| `tools/uxe-tex16-proj.cx` | DROP | D02 应用素材 |
| `tools/v01x-admission-collect.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/v01x-measure-merge.cx` | DROP | D06 专项测量或实验 |
| `tools/v01x-measure-probe.cx` | DROP | D06 专项测量或实验 |
| `tools/v020-unit-profile.cx` | DROP | D06 专项测量或实验 |
| `tools/verseq-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/version-doctor.cx` | DROP | D03 旧构造与发布线 |
| `tools/version-inject.cx` | DROP | D03 旧构造与发布线 |
| `tools/version-metrics-gen.cx` | DROP | D03 旧构造与发布线 |
| `tools/version-metrics.cx` | DROP | D03 旧构造与发布线 |
| `tools/wf-lint.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/whole-front.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/whole-function-origin.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/whole-stage-material.cx` | DROP | D04 旧 NN/材料/目标模型 |
| `tools/win-argv-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/winstate.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/word-gen.cx` | DROP | D05 原仓派生表与盘点 |
| `tools/word-sub.cx` | DROP | D08 未立项的维护辅助与合同检查 |
| `tools/zero-wave.cx` | DROP | D08 未立项的维护辅助与合同检查 |

按 Git 路径计数：递归 2024 个 `.cx`，其中 `check-*` 1148 个、非检查 876 个 = MIGRATE 20 + DROP 839 + SUPERSEDED 17。根层 1783 个，其中 `check-*` 1144 个、非检查 639 个 = MIGRATE 20 + DROP 602 + SUPERSEDED 17。

## 迁移候选的 cxlib/dv 依赖闭包

| 模块 | 归属 | 直接模块边 |
| --- | --- | --- |
| `cxlib.chaincall` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.limits` |
| `dv.ownernorm` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.trailer` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.commitpaths` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.sessionroot` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.limits` |
| `cxlib.commandlimits` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.limits` |
| `dv.procid` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.globspan` | cx-pkgs/pkgs/ (复用现有 API 优先) | 无 cxlib/dv 直接依赖 |
| `cxlib.runnerprep` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.runneridentity`, `cxlib.tlibpkg` |
| `cxlib.netpack` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.releaseseq` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.releaseversion` |
| `cxlib.outfmt` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.cxroot` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.pragmaword` | cx-pkgs/pkgs/ (复用现有 API 优先) | 无 cxlib/dv 直接依赖 |
| `cxlib.awpath` | cx-pkgs/pkgs/ (复用现有 API 优先) | 无 cxlib/dv 直接依赖 |
| `cxlib.genkit` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.awpath`, `cxlib.projectroot` |
| `cxlib.testplan` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.limits` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.runneridentity` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | `cxlib.productpkg` |
| `cxlib.tlibpkg` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.releaseversion` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.projectroot` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
| `cxlib.productpkg` | cx/tools/lib/ (按 cx 合同重接，不整包搬) | 无 cxlib/dv 直接依赖 |
