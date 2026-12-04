/* port/src/frame_parity.c: the frame parity word (include/frame_parity.h), which the PS2 keeps in the scratchpad at
   0x70003ffc; on the PC a variable, read and written by the game through DW2_FRAME_PARITY and read by the natives.

   One reader is a matched unit outside this repository (artifacts/sdk_assisted .../slot-B/check_hit_part_frame.c,
   the link's source for check_hit_part in every release): its PC copy reads this variable too (a `PC_SDK_PATCH`
   entry in tools/pc_port/pc_syntax.py), so the port no longer defines check_hit_part again. */
int dw2_frame_parity;
