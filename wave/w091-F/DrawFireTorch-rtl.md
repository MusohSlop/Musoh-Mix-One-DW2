# DrawFireTorch RTL closure

Result: `09c0d278`, 916 code bytes and 32 owned `.data` bytes at original
`0x379120` all MATCH. The existing `2.9-ee-990721-divnop` frontend and
`2.9-ee-991111a` assembler are unchanged. No header edits or new assembly.

## Native change

Keep a fixed pointer to the first W component, initialize it before the two
clip-row pointers, and index that component base in the normalization loop:

```c
w = &screen[0][3];
row1 = (EffectVector *)screen[1];
row2 = (EffectVector *)screen[2];
for (i = 0; i < 4; i++)
    sceVu0DivVectorXYZ((EffectVector *)screen[i],
                      (EffectVector *)screen[i], w[i * 4]);
```

This uses ordinary matrix indexing. The source contains no pointer bitwise
operations, alignment changes, padding, or register restrictions.

## Cause isolated in intermediate output

The helper baseline from `4d80eaa5` scores 11. Its loop pass creates the W
address, then the two invariant clip-row addresses, then a copy into the
strength-reduced W cursor. CSE2 leaves the separated address/copy pair intact.
Combine folds that pair into an `ior` because the stack base has known zero
alignment bits. The final code has the required `ori s1,sp,12`, but the clip
rows occupy the wrong saved registers.

The parent improvement `7ec2d645` scores 4. Its explicit row1/row2 setup fixes
those saved registers, but leaves the loop-generated W address adjacent to
its cursor copy. CSE2 reverses/coalesces that copy, and flow deletes the dead
copy. Combine now sees only a standalone addition and leaves
`addiu s1,sp,12` in place.

The final fixed indexed W base preserves the useful order: W address, clip
rows, then the loop-generated cursor copy. It therefore keeps both the
parent's register assignment and the baseline's natural combine opportunity.
An explicitly incremented W pointer does not work: it has no separate
loop-generated cursor copy to combine.

## Bounded checks

1. Baseline helper source with RTL dumps: 11.
2. Parent row-lifetime source with RTL dumps: 4.
3. Clip-row assignments inside normalization loop: 13, rejected.
4. Explicit incremented W cursor initialized before clip rows: 10, rejected.
5. Fixed indexed W base initialized before clip rows: 0.

A separate final compile and `tools/check.py --all --relocate` verified the
retained source and its owned data. Full result is
`scratch/f091/torch_wbase_final.check.json`; compiler dumps are named
`scratch/f091/torch11.i.*`, `torch4.i.*`, and `torch_wbase.i.*`.
The import-only commit `741c8c43` is not a new gain and should not be integrated
separately into the parent branch.
