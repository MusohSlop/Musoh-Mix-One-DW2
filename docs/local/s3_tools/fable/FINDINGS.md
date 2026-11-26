# KMakeSp: findings of the Fable thread (2026-11-26)

Result: byte MATCH in plain C, no devices, sidecar profile (`2.9-ee-990721-divnop-1104` + `2.9-ee-991111-01-swap`).
Source: `src/game_c/044_kanji/KMakeSp.c` at matching-s3 292b17cc (tools moved in 364598a7). s2 installs the same file
under its claim; main merges and proves. Path: installed 304 -> 58 (this thread) -> 31 (s2, uv block) -> 0.

## What the original source has that the drafts did not

1. **right and bottom are multiply-accumulate insns.** In the listing `mult a0,v0,t2` / `addu v0,a0,a2`: the product sits
   in a scratch register and the sum returns to the first factor's register. That is `*mul_acc_si_r5900` split after reload.
   Combine only builds it when `r5900_madd_profitable_p` holds: no insn in the add's LOG_LINKS sets the addend. LOG_LINKS
   run from the FIRST use of a value to its setter, so `x0 = x << 4, y0 = y << 4;` must come before `(x + w) << 4` and
   `(y + h) << 4`. As one insn of cost 4, bottom's chain is one step shorter: last_y/moji_h get priority 101 against
   gScreenX 100, which gives the first 16 instructions, ly in s1 and top's divide before the quotient's. No trap or pin needed.
2. **x, y, w, h are reused for the texture rectangle.** They die twice, so x and y are global pseudos: local-alloc never
   ties them, the other operand is tied instead (u1, v1 land in the temporary's register), and both lives share a register
   (left and u0 in a2, top and v0 in t1).
3. **`y = fr * size; ... y += 1;`** (s2): the product is set straight into y (`mult t1,a0,s6; addiu t1,t1,1`).
4. **xyz is `unsigned short x, y; unsigned int z;`** as in KPutsSeatSub, not a bitfield view, and **the divisions read
   `kc.sprite[id].first` and `.last` directly.** Short stores do not alias int loads; they reach the `last` load only
   through the first division's zero-byte trap (a trap takes every pending store). In sched2 the id load then no longer
   waits for the x/y stores, the z stores drop below the kc loads' own chains, and cursor_x, offset_x, offset_y, cursor_y
   come out in the original order. Bitfield + direct reads scores 36, short + first/last locals 594, both together 0.

## Method

- Read register ties as evidence of insn shape (scratch product = mul_acc; result in the second operand's register =
  first operand is a global pseudo; two unrelated values in one odd register = one variable).
- Work out which sched1/sched2 priorities the listing needs, test them with the oracle compiler, then look for the plain C
  whose dependences give those numbers. sched2 keeps sched1's order among insns that tie, so check both dumps.

## Tools here (diagnostic only, never part of a match)

- `oracle_patch.py`, `oracle_patch2.py`: applied to a copy of s2's bdiag tree, guest `~/dw2-cache/fable/bo/gcc/cc1`.
  `DW2_S1FORCE=file` forces the sched1 issue order (insn uids); `DW2_S1DEPS=file` adds or removes dependences
  (`A B a|t|x`); `DW2_S1PRIO=file` shifts priorities (`uid delta`); `DW2_S2*` do the same after reload.
- `oc.sh` (one compile with dumps), `mo.py` (forced orders in parallel), `md.py` (dependence/priority specs in parallel),
  `vr.py` (grid of source variants: score, main-block mismatches, size), `ord.py` (sched1 order from a dump),
  `osr.py` (order search; not what found the match). Variant specs `s1.py`, `s2g.py`, `s3g.py`; drafts `plain_58.c.txt`,
  `match_raw.c.txt`, `match_clean.c.txt`.
