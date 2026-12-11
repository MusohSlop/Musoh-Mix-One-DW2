# Pad sample-counter asynchronous writer audit

`g_n32VSyncPadCounter` has a binary-proven VBlank writer (PROCESS.md route A). The targeted CheckPadData RTL phase found an authoritative scratch MATCH after qualifying this object, but no shared header or frozen exact consumer has been changed by D. The root integrator owns consistent declaration rollout and exact-consumer recheck.

## Interrupt chain in SLPM_620.05

- `set_main_callback` at0x2010a0 materializes `main_callback` in a1 at0x201164/0x20116c, sets interrupt cause2 in a0 at0x201174, and calls `AddIntcHandler` at0x201188.
- `main_callback` at0x200c40 calls `CheckPadVSyncCallBack` at0x200fdc, then `CheckPadData` at0x200fe4.
- `CheckPadVSyncCallBack` at0x216258 reads `g_n32VSyncPadCounter` at0x2162cc,0x216318,0x216394; it writes `(counter+1)%2` to the whole object at0x2163d0.
- The synchronous `check_pad_data` at0x201ad8 also calls this callback and CheckPadData. Thus the sampling counter is shared with the registered interrupt path.

## Declarations and consumers

The only source declarations/references found by the whole source/include search are:

1. `src/game_c/013_padfunc/CheckPadData.c`: currently combined `extern int g_bSoftReset,g_n32VSyncPadCounter;`, read when deriving the number of samples, and zeroed at function end.
2. `src/legacy/slot-D/src/slot_D219.c`: standalone `extern int g_n32VSyncPadCounter;`, the exact callback body described above. Accepted unit is `D/slot_D219@990721+as991111.G8.c.R`,388 B, compiler990721, assembler991111,G8. No bindings.

`include/013_padfunc.h` has no counter declaration. The legacy callback defines its own Info216/Work216 views and declares `g_aPadInfo` with Info216; directly including the existing full013 header would conflict with PadInfo. A minimal shared globals/counter header can provide `extern volatile int g_n32VSyncPadCounter;` to both consumers without changing exact bodies. Root must keep every declaration consistent. Registration/call-chain functions do not directly reference the counter.

## Concrete scratch result

`CheckPadData` authoritative MATCH672 B at0x215d80, unchanged990721/as991111a/G8, no owned local data. Object/source/check under `scratchpad/nov17-D/CheckPadData.rtl4.*`; root can apply `CheckPadData-volatile-candidate.patch` after replacing the temporary local qualifier with the chosen shared include.

Five compiler invocations: baseline4, explicit neutral104, derived pressure pointer116, separate analog pointer38, proven volatile counter0. The original explicit neutral initialization fixes li127/add21/li3 order but extends the output base lifetime from16 to17 and lets the reused pointer outrank it (20refs/17 versus22refs/18). Separating the analog and extra pointers restores allocation and all output-loop bytes, but lets GCSE hoist the counter load before that loop. Whole-object volatile correctly prevents that asynchronous read from moving, giving MATCH.

This is an evidence-backed global correction, not a generic volatile scheduling workaround. D restored the owned accepted source/sidecar to the prior4-score state pending root consistency work and does not yet count this scratch result as an accepted exact gain.

## Root consistency result — rejected

Root compiled the exact callback with the same whole-object qualifier: `build/pad_counter/callback_volatile.o` remains388 B but scores5. Original branch offset0x78 targets0xc8 and carries the a0 move at0x7c; the qualified version targets0xc0 and has a NOP at0x7c, because volatile forces the second read on the original nonzero path. Root changed no tracked files. The callback body is frozen, so the scratch CheckPadData MATCH cannot be accepted under consistent declarations. CheckPadData remains4; this candidate patch is rejected evidence only, not an integration request. The asynchronous writer audit remains factual, but it does not override the exact-consumer consistency requirement.
