s5 local-alloc tools (from s5 round 17, helper V; used to match kpmDispCreate)

ls2.py  LREG_DUMP
    Re-runs GCC 2.95 local-alloc for block 0 of a -da .lreg dump. It is derived from s3's
    docs/local/s3_tools/lalloc_sim.py and adds what that tool lacks for EE code:
    DImode/TImode qtys (the "bytes;" field is optional), callee-saved s-regs, call-crossing
    qtys, hard-register lifetimes and copy suggestions (qty_phys_copy_sugg).
    It prints each qty's priority and the hard register it gets. On kpmDispCreate it matched
    the build's real allocation for every qty that mattered.
    Block 0 only, as written. Adjust the '(note 2 ' / 'End of basic block' slice for other blocks.

srch.py  LREG_DUMP FIRST_UID LAST_UID TARGET [ITERS] [SEED]
    Anneals over dependency-legal sched1 orders of the insns between FIRST_UID and LAST_UID,
    scoring each order with the ls2 model against TARGET, a comma list of pseudo:hardreg
    pairs (the original's allocation read from its asm). It writes best_SEED.txt with the
    best insn-uid order. Read that order, then find a source statement order that makes
    sched1 issue it (sched1 breaks priority ties in source order, and a longer live range
    lowers a qty's priority).

Workflow: dmp.sh the candidate, run ls2.py on a.c.lreg (or a.i.lreg), compare with the
original's registers, then use srch.py to find the order and turn it back into C statements.

Any block: set BLK=<text that starts the block in the dump> and BLKNO=<block number> (environment) for ls2.py and srch.py; default is block 0.
