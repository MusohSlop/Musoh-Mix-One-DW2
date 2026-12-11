# Wave 109 H

Implemented conservative incremental verification in `tools/check_changed.py` and
preserved its temporary-Git gate tests in `wave/w109-H/test_check_changed.py`.
Nine changed wave109 units compiled/checker-tested with actual expected MISMATCHs;
zero invalids, exact regressions or unexpected matches. This did not rebuild or
recount unchanged functions. Tool commits: `7d8c3c24`, `c5298340`, `a832937a`.

## Class B compiler investigation: unresolved

Read-only evidence from five unchanged-source diagnostic compilations, using each
canonical sidecar's pinned profile plus `--flag=-da --keep-asm`. Source/headers were
read from main `46f315ff` (after fully verified checkpoint108 `968a3b13`); no checker
MATCH or new progress claim follows from these diagnostics. Toolchain files,
profiles and game sources remain unchanged. Private outputs: this slot's
`scratch/shortloop109/`; no dumps or binaries committed.

Counts below exclude the closing backward branch, and omit standalone USE/CLOBBER
patterns, matching `03-shortloop-early.patch`'s distance convention.

| Loop | After loop / CSE2 | After flow / combine / regmove | Evidence |
|---|---:|---:|---|
| InitDispList | 4 | 4 | Stores23/26, decrement32, pointer advance34; already4 in initial RTL. Combine reports zero successes. |
| InitDispData | 4 | 4 | Corresponding UIDs107/110/116/118; already4 in initial RTL. |
| InitLocalLight, exact control | 5 | 4 | Self-copy80 is deleted by flow; remaining27/37/74/92. |
| FreeSelectCharaModels | 6 | 6 | Load56, inner branch58, argument copy61, call63, decrement114, pointer advance72. |
| init_event_motion, inner loop | 6 | 6 | Load98, shifts100/104, add106, pointer advance223, decrement246. |

Moving padding before combine therefore does not fix these canonical sources.
Moving before flow changes the exact InitLocalLight control from two inserted
NOPs to one, while leaving both display-list loops unchanged: the wrong direction.
A blanket rule ignoring argument copies also lacks support: exact call loops
retain real argument moves in their call delay slots.

An independent original TU025 loop rules out simply lowering that TU's threshold
from6 to5. Exact `FreeDispBuffer`, pinned shortloop profile, has this second loop:

- `0x2302b8`: call FreeDispData; argument move in call delay slot;
- `0x2302c0/0x2302c4`: two NOPs;
- `0x2302c8/0x2302cc/0x2302d0`: decrement, back branch, pointer advance.

Four counted operations require two compiler NOPs. The pinned assembler skips
call-loop padding, so threshold5 would lose a required NOP. TU025's complete
original loop census finds no other independent padding case beyond this loop
and InitDispList/Data; the other short loops are natural or inner-unpadded.
The original display-list loops' NOP/decrement/NOP interleave remains unexplained.
No distinct TU revision, general replacement rule or compiler patch is justified.

Reproduction, in an isolated checkout of `46f315ff` with existing private runtime
available through `DW2_EE_TOOLCHAIN` (no compiler rebuild or profile sweep):

```python
import json, subprocess, sys
from pathlib import Path
root = Path.cwd()
out = (root / 'scratch/shortloop109').resolve()
out.mkdir(parents=True, exist_ok=True)
units = ['025_dispunit/InitDispList', '025_dispunit/InitDispData',
         '024_ddinit/FreeSelectCharaModels', '056_eventini/init_event_motion',
         '011_light/InitLocalLight']
for name in units:
    src = root / 'src/game_c' / (name + '.c')
    flags = json.loads(src.with_suffix('.unit.json').read_text())['compile']
    pp = out / (src.stem + '.i')
    subprocess.run(['cpp', '-P', '-undef', '-nostdinc', '-I',
                    str(root / 'include'), str(src), '-o', str(pp)], check=True)
    subprocess.run([sys.executable, str(root / 'tools/ee-gcc/compile.py'),
                    str(pp), '-o', str(pp.with_suffix('.o')), *flags,
                    '--flag=-da', '--keep-asm'], cwd=out, check=True)
```

Read the `.loop`, `.cse2`, `.flow`, `.combine` and `.regmove` dumps between each
backward conditional branch and its target label. Independently inspect original
FreeDispBuffer with the existing binutils wrapper:

```sh
python3 tools/mips-binutils/run.py objdump -d -z --start-address=0x230268 --stop-address=0x2302ec inputs/extracted/SLPM_620.05
```

Stopped after ruling out the two hypotheses; existing compiler pins preserved.

## Queued UpdateCobj permutation

Prepared only `040 UpdateCobj` (0x254840), canonical main `06a94e38`; no prior
same-draft automated search found after reviewing A/C/B histories. Existing C
normal-helper24, edge-aggregate17 and B scoped-pointer17 rejections were reviewed.
Canonical baseline and protected parser/generator roundtrip both freshly score4,
568/568B, six grounded relocations, whole checker valid MISMATCH, no owned-data
ranges reported. Existing exporter verifies the target object's original bits.
Private queue `scratch/perm_UpdateCobj4` protects the complete primitive/header
prefix with existing PERM_IGNORE/PERM_PRETEND; roundtrip retains that prefix.
All37 pass weights are explicit: only statement and declaration ordering enabled;
volatile/temp generation, type/ABI/literal/padding/fake-expression changes disabled.
No search launched; awaiting root's CPU release behind B/D.

Root released the queue for one300s nice19 single-worker run, stop-on-zero.
Completed542 iterations with66 generated compile failures; normal timeout124,
no saved improvements or candidates. Only the two prepared ordering passes ran.
Fresh canonical source rebuild and full checker retain score4,568/568B,
six grounded relocations and no owned-data ranges. Source unchanged; CPU released.
Private setup, search log and final actual checker JSON remain in the queue.
