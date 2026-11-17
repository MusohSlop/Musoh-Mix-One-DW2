# Wave 091 B — library

- exact 0x3023b8 sceCdReadIOPm (328 bytes): unsigned RPC address fields in CdReadData. Fresh check.py MATCH plus owned .rodata (12 bytes). All 42 affected CD units MATCH.
- nonmatching 0x327318 _request_end: 5 -> 3; explicit callback local, remaining client v1 vs a0 allocation. Bounded 8 builds.
- parked sceGsSetHalfOffset/2 at 2: seven additional type/control-flow forms on first twin did not improve the scheduler tie.
- nonmatching 0x307ae8 kpmViBufAddDMA: 81 -> 54; loop-local DMA tag ID improves argument evaluation. Remaining arithmetic grouping and saved-register allocation. Bounded 8 builds.
- parked sceSifExecRequest at 14 (four new count forms) and _decodeOrSkipField at 64 (seven profile/boolean forms); no improvement.
