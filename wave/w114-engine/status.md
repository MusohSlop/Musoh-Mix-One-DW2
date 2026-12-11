# Stage renderer archive review

Archived stage initialization commit `3264df2e` was outside main. It reproduces the original 2,288 bytes with the current header and pinned profile. The checker resolves 143 code relocations and matches the complete 108-byte jump table. The POSTBL position tables remain external, as recorded in `status/open_data_items.md`.

The original static initializer at `0x2e0f78` takes the address of the three-byte fog color at `0x3bcf20` and uses it for the second and third byte stores. Archived commit `7c15e570` explains how the pinned g++ can preserve this address. Its ordinary one-element array initializer lowers through an element pointer, and the constructor assigns the blue, green and red members. The array form reproduces the instructions and owned data. The scalar and array representations have the same byte layout, and the original accesses establish only offsets 0–2. The exact legacy `SetFogColor` setter writes those three bytes through a byte-array view. That setter does not establish an original C++ array declaration.

Changing the provisional shared declaration affects `CreateStage`, the generated static initializer, `RenderStage`, and `RenderObject`. `InitStage` also includes the header, though it does not access the color. Scratch checks with the current header and only the archived fog edits reproduced all five functions. The two renderers access element zero and retain their existing call arguments.

| Function | Code bytes | Grounded relocations | Matching owned bytes |
|---|---:|---:|---:|
| Static initializer | 200 | 15 | 159 |
| CreateStage | 800 | 44 | 180 |
| RenderStage | 796 | 24 | 0 |
| RenderObject | 524 | 17 | 28 |
| InitStage | 2,288 | 143 | 108 |

The existing exact legacy setter does not include the shared header. Its declaration and offsets were left intact. The fog changes remain in scratch pending a shared-header review and full regression.
