# Write2048 trio (050_memcard, US): findings of the f1 thread (2026-11-27)

Result: Mc2ExtIcoMakeWrite2048, Mc2ExtGameMakeWrite2048 and Mc2ExtGameMakeWrite2_2048 are byte MATCH in plain C on the
sidecar profile (2.9-ee-990721 + 2.10-ee-001003-1), no devices.

## What the drafts had wrong

The score-13 drafts read the join (`lui v0; addiu v0,v0,2784; lw v0,16(v0)`, nop in the Mc2GetMcType slot, command address
in s0) as "a card pseudo with REG_EQUIV Mc2Data that got no hard register". That is not what happens:

- Forcing the card pseudo unallocated (diagnostic cc1, DW2_NOALLOC) gives score 20: reload loads the address with
  gen_reload, which goes through the movsi expander and splits it (lui v1 / addiu v1); reorg then hoists the lui into the
  switch delay slots.
- The original's pair is one unsplit `la v0,Mc2Data` (length 8, so reorg cannot hoist it; case 1 of the same function
  has the split form and its lui is hoisted). Before reload move_operand rejects a symbol source, so the insn was made
  after reload.
- It is made by jump2's cross-jump (jump.c find_cross_jump): when two tails differ in one insn and both insns carry a
  REG_EQUAL/REG_EQUIV note with the same constant, both sources are replaced by the constant so the tails merge. After
  reload `(set v0 (symbol_ref Mc2Data))` is valid and prints as `la`.

## The source shape

The result inline has one arm per case label (case 0: load; case 1: -11; case 2: load; case 3: -11; default: load), as
CalcMcSize's CalcResult already has. cse follows jumps into the single-use case-0 and case-2 labels, so in those arms
`&Mc2Data` becomes `&Mc2Data.command - 12` (a related value of the sync block's argument); that use keeps the command
address in s0 across both calls. The default label has two uses, so its `&Mc2Data` stays lo_sum on the shared HIGH (s4).
Three tails `base = ...; lw v0,16(base)`, two different base insns, all REG_EQUIV Mc2Data: cross-jump rewrites them to
`la v0,Mc2Data` and merges them. A merged `case 0: case 2: default:` arm (HandleResult, CardResult(card)) has nothing
to cross-jump, which is why every card/cmd draft stopped at 13.

Lesson: an unsplit `la` of a large symbol where the hard register set is not full is a cross-jump signature: look for
duplicated arms in the source, not for an unallocated pseudo. `lascan.py` lists every unsplit la in the built units.

## Tools here (diagnostic only)

- `u.py` (guest ~/dw2-cache/f1): US trial of one source: cpp -DDW2_REGION=1, cc1, as, tools/diff.py against SLUS_200.79.
- `gpatch.py`: adds DW2_NOALLOC="regno,..." to global.c; plain-990721 tree at guest ~/dw2-cache/f1/bp (cc1 in bp/gcc).
- `rtl.py DUMP FUNC`: one line per insn of an RTL dump. `lascan.py DIR...`: unsplit la in every unit's .s.
- `put.py`, `run.sh`, `show.sh`: copy variants to the guest and score or diff them.
