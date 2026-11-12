# Mc2Data volatile audit (wave 1, m7)

Object: `Mc2Data`, .data 0x371328, 152 bytes (ELF .symtab). Field offsets as used by memcard.c:
0x00 state, 0x04 pending, 0x08 retries, 0x0c command, 0x10 result, 0x14 port, 0x18 slot,
0x1c type, 0x20 free, 0x24 formatted, 0x28 handle, 0x2c add_directory, 0x30 first[5],
0x44 second[5], 0x58 free_true, 0x5c work, 0x60.. message/UI fields.

All addresses below are from the original ELF (`inputs/extracted/SLPM_620.05`), pinned objdump.

## Verdict

**Grounded, but only for three fields: `type` (0x1c), `free` (0x20), `formatted` (0x24).**
No asynchronous writer exists for any other field (state, pending, retries, command, result,
handle, work, free_true, message, ...). `include/050_memcard.h` therefore qualifies exactly
those three members `volatile` and nothing else.

## Asynchronous writer chain (type / free / formatted)

1. Game call site, `Mc2GetInfo` 0x286d10:
   `0x286d74 addiu a2,s0,28` (&Mc2Data.type), `0x286d7c addiu a3,s0,32` (&Mc2Data.free),
   `0x286d80 addiu t0,s0,36` (&Mc2Data.formatted), `0x286d84 jal sceMcGetInfo`.
   This is the only `jal sceMcGetInfo` in the binary.
2. `sceMcGetInfo` 0x3043d0 (libmc.c) saves the three pointers in gp-relative statics
   (`0x30447c sw a2,-19776(gp)`, `0x304480 sw a3,-19772(gp)`, `0x304488 sw t0,-19768(gp)`), then calls
   `sceSifCallRpc` (0x3044bc) with mode 1 (SIF_RPC_M_NOWAIT, `0x3044b4 li a2,1`) and end function
   `t3 = 0x304388` (`0x304498 lui t3,0x30` / `0x3044ac addiu t3,t3,17288`) = `mceGetInfoApdx`.
3. `mceGetInfoApdx` 0x304388 (static, libmc.c) stores through the saved pointers:
   `0x30439c sw v0,0(v1)` (*type), `0x3043b0 sw v0,0(v1)` (*free), `0x3043c4 sw v0,0(v1)` (*format).
4. The end function runs in interrupt context: `_request_end` 0x327318 (sifrpc.c) calls it via
   `0x32736c jalr v0` (client+0x1c, arg client+0x20) and then `0x3273a4 jal iSignalSema` (the
   interrupt-only SignalSema). `_request_end` is registered by `sceSifInitRpc` as a SIF command
   handler (`0x3270bc lui a1,0x32` / `0x3270c4 addiu a1,a1,29464` = 0x327318, `0x3270e4 jal
   sceSifAddCmdHandler`). SIF commands are dispatched by `_sceSifCmdIntrHdlr` 0x326e60, which
   `sceSifInitCmd` registers as a DMAC interrupt handler (`0x326ae4 lui a1,0x32` / `0x326aec addiu
   a1,a1,28256`, `0x326af0 jal AddDmacHandler`).

So the three fields are written by a DMAC interrupt handler at an arbitrary time after
`sceMcGetInfo` returns, which is exactly the case the project rule admits.

## Fields that are NOT asynchronously written

- `command` (0x0c) / `result` (0x10): every game site passes them only to `sceMcSync`
  (e.g. `Mc2Sync` 0x28cc70/0x28cc78, `Mc2EndData` 0x28cc14/0x28cc1c, `McExit`, `MCardEndGame`,
  `MusouMCardGameStart`, and the `addiu a2,s0,4` before each `jal sceMcSync` in the Mc2* wrappers).
  `sceMcSync` 0x3042a0 writes them synchronously inside the call (`0x304344 sw v0,0(s1)`,
  `0x304360 sw v1,0(s2)`); it registers nothing.
- Every other Mc2Data address-of in the binary (scan of all lui/addiu pairs resolving into
  0x371328..0x3713c0 and their derived bases) is either a local base for direct field access or a
  loop pointer over `first[]`/`second[]` (Mc2InitData, MMcCardChkSub, CalcMcSize,
  MusouMCardGameStartInit/Kakunin, MCardInitGame). None is passed to an SDK routine that keeps it.
- Other libmc entry points used by memcard.c keep no Mc2Data pointer: `sceMcChdir` gets
  pwd = NULL (`Mc2Chdir` 0x28705c `move a3,zero`), `sceMcGetDir` gets table 0x4360c0 (outside
  Mc2Data, `Mc2GetDir` 0x287b0c), `sceMcRead` gets the caller's buffer (async `mceIntrReadFixAlign`
  writes only into that buffer).
- No memcard.c function is reachable from an interrupt handler or a secondary thread: the reverse
  call graph of all 77 memcard.c functions (93 functions) has no address-taken member other than
  `_start`/`main` chain functions and the three step tables `mmc_func00/01/02` (0x3711d8..0x37130c),
  which are dispatched synchronously by `MemoryCardProcess` (0x2839cc, 0x283a2c, from
  `OptionMCardLoop`), `MusouMCardGameStart` (0x28c400) and `MemoryCardProcessGame` (0x28dd74, from
  `StageClear`). No memcard function address is passed to AddIntcHandler/AddDmacHandler/CreateThread
  or to any sceMc*/sceSif* routine.

## Consequences

- `Mc2GetMcType` (reads `type`) is a legitimate volatile match.
- Provisional matches **do not stand** under the field rule: `Mc2Sync` (needs volatile `pending`),
  `MMcSaveEnd` (volatile `state`/`message`), `Mc2GetMcResult` (volatile `result`). With only the
  three grounded fields volatile they rebuild to MISMATCH (scores 1, 8, 5). `MMcFormat` stays
  excluded (score 76 without volatile state/result).
- Diagnostic only (not counted, not committed as a source): with the whole object declared
  `extern volatile MC2DATA Mc2Data` these and most other memcard.c near misses rebuild to MATCH
  (see the wave report). The original code shape (re-reads of `free_true`/`handle`/`work`, unfilled
  stores to `state`, `addiu base` + `lw off(base)` for single fields) is consistent with the original
  programmer having qualified the whole `Mc2Data` object. Whether "an asynchronous writer of that
  object" admits whole-object qualification when the writer touches three of its fields is a policy
  decision for root; this audit applies the strict field-level reading.
