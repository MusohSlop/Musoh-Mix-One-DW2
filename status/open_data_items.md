# Open data items (not functions; tracked for later data verification)

- POSTBL_* position tables of 131_StageRender (start 0x3b4d28, 8 mod 16, after other files' typeinfo strings): declared
  extern in InitStage__2SRi7OP_TIME10OP_WEATHERfb; no unit owns/verifies their bytes yet. Extracted float initializers
  were saved by big7g (scratch). A data-only unit with `section_ranges` could own them later.
