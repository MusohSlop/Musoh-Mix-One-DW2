Checkpoint108: 3,339/3,704 functions (90.146%); 773,736/1,183,728 function bytes (65.364%) byte-identical.

All 2,658 units freshly rebuilt. Zero failed builds/bindings/claims, zero unexpected matches, no previously exact functions lost. Plain C/C++: 2,779/604,888B; shared macros: 355/157,920B; original assembly: 205/10,928B.

Newly counted since107: SMES_DrawMess (1096B), plain C, no owned data. Native typed sprite fields and canonical per-vertex stores reproduce the original.

Integrated native partials include object loaders, collision and weapon trails, AI targeting, text/briefing rendering, models, textures and libraries. NewCobject(void) shared declaration correction preserves both previously exact consumers and this full rebuild. The minimap unit-unit source now uses the precise original float literal; its owned24B literals and8B data validate with unchanged bindings. These partials remain excluded from exact totals.

Checkpoint107 nonmatching-object audit checked366 canonical objects; only the corrected minimap literal was invalid. Later worker commits and queued automated-search setup are included in the all-branches backup separately from verified main totals. Original inputs and previously exact functions remain frozen. Toolchain/runtime and SDK prerequisites remain separate Drive files.
