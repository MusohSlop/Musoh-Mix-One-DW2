Checkpoint 097: 3,304 / 3,704 functions (89.201%); 740,664 / 1,183,728 function bytes (62.570%) byte-identical.

Compared with 096: +1 function / +1,772 bytes. Compared with 090: +45 functions / +30,156 bytes. Plain C/C++: 2,758 / 586,232 B; shared macros: 341 / 143,504 B; original assembly: 205 / 10,928 B.

All 2,658 units rebuilt; zero failed builds/bindings, zero failed exact claims and no previously exact functions lost. 400 functions remain nonmatching; no TODO bodies. KPrintf now matches through native EE varargs, decimal/hex helpers, a shared numeric variable and a local format cursor. SDK-assisted helpers last rebuilt at checkpoint095:121/123 compliant; shared macros unchanged since then.

Native collision, geometry, text transfer and RPC recoveries retain substantial reductions in differences but remain uncounted. Additional worker progress in the bundle is separate from these verified main totals. Reconstructed toolchain v2 and SDK-assisted snapshot008 remain separate Drive prerequisites.
