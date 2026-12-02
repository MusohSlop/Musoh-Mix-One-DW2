/* frame_parity.h: the frame parity word, which of the two packet buffers the game is building (0 or 1).

   The PS2 keeps it in the scratchpad at 0x70003ffc: set_main_callback sets it, main_callback and movie_endingfunc
   flip it, and about 140 functions read it to pick their half of a double-buffered packet or matrix. The PC build
   keeps it in a plain variable, dw2_frame_parity (port/src/frame_parity.c), which the natives (port/src/native_stage.c,
   native_model.c) read too; nothing on the PC reads or writes the scratchpad word any more (native plan Step 9.2,
   docs/pc_port/native/memory/scratchpad.md).

   DW2_FRAME_PARITY is the word as an int; DW2_FRAME_PARITY_ADDR its address, for the sites that read it through
   another type (`*(volatile int *)`, `*(unsigned int *)`, `int *p = (int *)...`). On the PS2 both expand to the
   address the matched code used, so every unit compiles to the same bytes. */
#ifndef DW2_FRAME_PARITY_H
#define DW2_FRAME_PARITY_H
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#ifdef __cplusplus
extern "C" int dw2_frame_parity;
#else
extern int dw2_frame_parity;
#endif
#define DW2_FRAME_PARITY_ADDR (&dw2_frame_parity)
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#endif
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
