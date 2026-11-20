RETIRED: lalloc_sim.py (the first version) did not reproduce real allocation (skipped DImode qtys, no s-regs, no
call crossing / hard-reg lives / copy suggestions). Use s5's ls2.py (docs/local/s5_tools/, guest ~/dw2-cache/s5/hV/tools/)
first; lalloc_sim2.py (helper YY) models the same fixes. lalloc_reord.py still edits a dump's insn order for either.

Local-alloc simulator (s3 helpers TT/WW, used to match OBackMake).

lalloc_sim.py LREG "(code_label N " : re-runs GCC 2.95 local-alloc qty priority/assignment for one basic block of a
  -dl dump (trial.i.lreg), printing each qty, its priority and the hard register it gets. SUM=0 env disables tied-ref
  summing. Check it reproduces the build's own allocation first.
lalloc_reord.py SRC DST "(code_label N " "A<B" ... : writes a copy of the dump with insn uid A moved just before uid B,
  so lalloc_sim.py can test which sched1 order gives the original's allocation. Then find a source change that makes
  sched1 issue that order (tied-priority insns issue in source order).
Typical loop: dump with tr.py ... --flag=-dl, copy trial.i.lreg locally, run reord + sim per candidate move, compare
  to the allocation read off the original's listing.

lalloc_sim2.py (helper YY): improved simulator - models hard-register lives, call-crossing pseudos (callee-saved
  only), lo_sum ties, copy suggestions and fake birth/death ranges; reproduced four OMakeMsgVifgt variants exactly.
lalloc_brute2.py tries every single insn move; lalloc_seq.py tests an explicit insn order; lalloc_prio.py computes
  haifa sched1 priorities (latencies: load 2, mult 4, div 37, store 2, anti 0; ties -> lower reg weight, then LUID).
