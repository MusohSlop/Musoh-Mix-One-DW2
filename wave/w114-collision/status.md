# Wave 114 collision audit

CalcPolyCamera retains its current score 35 draft. The original loads the vertex pointer once and carries it across two aligned local copies. A scratch copy primitive with explicit alias-set-zero 16-byte input and output operands recovered that single pointer load and scored 25 at 984/984 bytes. The first-copy-only form scored 113, the cached vertex form scored 43 and the returning-pointer form scored 69. The precise copy remains a partial candidate for a separate shared review.

SetCobjPoly improved from 23 to 11 by storing the plane distance in the two native vertical-test arms. It reproduces the original f21 zero save and hoist and the second normal.y read. The original shares the distance store in a branch delay slot. The draft still duplicates it and moves neg.s. Fresh pinned whole check reports valid MISMATCH, 800/792 bytes and no owned data.
