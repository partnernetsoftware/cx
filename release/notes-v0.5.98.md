# cx v0.5.98 发布说明草案

> **ARM64 notice**: The v0.5.98 ARM64 slices (Apple Silicon macOS, Linux ARM64, Windows ARM64) are **not usable** in this release (all 3 x86_64 targets — Linux x86_64, Intel macOS, Windows x86_64 — are verified PASS):
> - `linux-arm64`: smoke `gap11_width` fails with `rc=5` (expected `42`).
> - `windows-arm64`: strict selfhost `gen2` crashes with `0xC0000005` (`-1073741819`).
> - `macos-arm64`: strict selfhost rejected by arm64 backend at `merged:118` (`cxm_name` 2D array).

## 编译器与运行库

- r9c-final：修复多维数组成员下标的 `sizeof`、结构体复制和成员寻址、成员函数指针调用，以及无符号整数宽度和 Linux x86_64 `pollfd` 的数组步长。加入二进制浮点格式化、正确舍入的十进制解析，以及浮点复合赋值和返回值比较修复。
- x86_64 类型分类：强制转换和分组表达式使用解析后的宽度、符号性和指针类型，不再从类型名或标识符的子串推断。枚举标签和 typedef 的拼写不应改变生成结果。
- x86_64 格式化：`printf` 和 `snprintf` 传递实际参数槽和参数数量，修复超过 12 个参数时的截断；回归用例涵盖 `*` 宽度、缓冲区截断及返回长度。
- L3 生命周期分析：区分裸 `&p` 与成员/下标读取，仅合并可达 `if/else` 路径，修复分支退出后及传出参重赋时的误报 `use-after-free`（保留真实 UAF 具名拒绝）。

## 发布验证

- 自举先比较 `g2` 与 `g3`。若字节不同，则构造 `g4`，要求 `g3` 与 `g4` 字节一致；两对均不一致则拒绝发布。构造收据记录实际验证的代际和摘要。
- 新增跨代行为对拍及模块检查，补充跨模块条件链和二级指针用例。字节定点不能代替运行结果对拍。
- 本文是草案，不是发布资格收据。各平台的最终状态以对应构造和原生验证收据为准。

## Known issues

- `struct-assign`：发布门当前仍将 `tests/oracle/pB_assign.c` 登记为未关闭；已合入的结构体复制修复不等于该用例已验证通过。
- Linux x86_64 的内置分级分配器仅支持单线程使用。`malloc` 和 `free` 操作共享空闲链表，不提供线程安全保证。
- `localtime_r` 和 `mktime` 使用 TZif 文件中的显式转换表，不解析文件末尾的 POSIX 时区规则。超过最后一个显式转换后仍沿用最后选定的偏移，未来夏令时切换可能不正确。
- ARM64：本草案未将类型转换、结构体成员寻址或数组衰减列为原生差分已验证。当前差分 oracle 的 CI 步骤仅跑 Linux x86_64；ARM64 交叉编译结果不计作原生通过。各 ARM64 平台须依据同一候选的原生运行收据单独确认。
- Intel Mac：`libc-file-handles.fgets-no-nl` 失败，无尾随换行的最后一行未按预期读出。
- Intel Mac：`libc-file-handles.fopen-append` 失败，追加后未按预期读出末尾 `Z`。两项已在 v0.5.97 参考 APE 的原生采集 [48598887067](https://github.com/partnernetsoftware/cx/actions/runs/48598887067) 实测；在 v0.5.98 登记为预期失败，到期日为 2026-12-16，负责人 `ompcdx2`。待 v0.5.99 定因，不记为通过。
- `windows-arm64`：自举交叉编译 `merged:112`（arm64 `A64_EXTENT` 20 位上限）已在本版修复（合入 `arm64-backend-rejects-8cfcde3.patch`）；原生 Windows ARM64 运行验证待后续 CI 收据。
- `macos-arm64`：`tests/conform-baseline.tsv` 尚无原生 conform 基线行（负责人 `ompcdx2`，待原生 macos-arm64 采集）。
- Per-target CI verification on `62ad0d65` ([run 48606246909](https://github.com/partnernetsoftware/cx/actions/runs/48606246909)):
  - `linux-x86_64`: PASS (full conform 48/48 + differential oracle 59/0/8 + selfhost `g2==g3` + win/x86_64 cross-compile).
  - `linux-arm64`: PASS (native conform 48/48 + lock/parity/ratchet checks).
  - `macos-x86_64`: PASS (native conform 38 PASS + 2 documented XFAILs expiring 2026-12-16, owner `ompcdx2`).
  - `windows-x86_64`: PASS (native minimal Windows conform subset + lock/parity checks).
  - `macos-arm64`: FAIL (no native conform baseline rows in `tests/conform-baseline.tsv` yet; owner `ompcdx2`).
  - `windows-arm64`: FAIL (selfhost cross-compile rejected at `merged:112`, arm64 `A64_EXTENT` 20-bit cap; owner `omp-ultra`, fix queued for v0.5.99).
