# cx 逻辑臂 v0.0.22 开发计划

## 目标
将 `parse_primary` 中字符串字面量拼接缓冲 `char tmp[2048]` 扩至 `char tmp[16384]`（16 KB），消除 `sha256_prelude`/`snprintf_prelude` 等 >2KB 多行字符串字面量在自举产物 `cx-gen1` 中被截断的问题，实现 `gen0 -> gen1 -> gen2` 字节级完全等价自举（`GEN1_EQ_GEN2=BYTE_IDENTICAL`）！

## 验收标准
(1) 仓内重建 5 目标 `/home/devali/repos/cx/cx.com`，`cx.com --version` 输出 `cx 0.0.22 (logic, 5-target APE)`；
(2) `tests/conform/check-cx-logic.cx` 新增 `long-str-lit-3kb` 用例，全量达到 `298/298` 零失败；
(3) 7/7 全部源文件联合自举实测 `gen0 -> gen1 -> gen2`，验证 `cmp -s cx-gen1 cx-gen2` 达到 **`GEN1_EQ_GEN2=BYTE_IDENTICAL`**！
