# Combined cc1 test (main, 11-25 17:20Z): 990721-divnop-olddor (patches 02, 07, 08, 11-14) + 03 short-loop padding

Built from the s2 `bld/od5d` tree plus patches 14 and 03 (cc1 and cc1plus), run as `2.9-ee-990721-combo` in guest checkout
`~/wt/maincombo` only (compile.py edited there, never on main). Build tree `/home/dw2/dw2-cache/main/slod`.

| profile (as 991111-01-swap) | exact units MATCH of 1,492 | uniform TUs of 291 |
| --- | ---: | ---: |
| 990721-divnop-olddor | 1,437 | 257 |
| 990721-combo | 1,236 | 165 |

combo gains 18 units and loses 219 (104 TUs: 047_option 16, 370_sifrpc 10, 060_briefing 9, 215_libdma 9 ...); 37 fail both.
So the patch 03 rule cannot be the one compiler: most files reject the padding before sched1.

The 18 gains sit in eight TUs: 009_gsfunc 1, 011_light 4, 017_minimap 3, 024_ddinit 2, 025_dispunit 3, 041_arrow 1,
049_item 1, 055_weapon 3. Seven of the eight have no loss, so the padding looks like a per-file property. Only 025_dispunit has
both (gains FreeDispBuffer, InitDispData, InitDispList; loses init_motion_table, SetDispHorse). combo would make 009, 011, 017,
049 and 055 uniform (024 and 041 still have functions that fail both).

Open rows (56, scored under combo/swap, divnop-olddor/swap, combo/991111a, shortloop/swap): no row scores lower under combo than
its queue score; 14 score higher (SetupObjects 877 -> 1037, CHumanObj 33 -> 98, AddTextureFromDIB 225 -> 286 ...).

Decision (main, decision 9): not pinned. It matches no open row; its only use is making five mixed TUs uniform at the closing audit.
Do not repeat. If 025_dispunit ever shows a rule that separates its five functions, that rule is the better short-loop patch.
