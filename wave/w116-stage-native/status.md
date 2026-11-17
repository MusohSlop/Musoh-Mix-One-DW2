# Stage reference packets

- draw_event_flag now advances through quadword reference headers and names the environment packet's `light[3][0]` field. Both reference loops read the count at offset 0, pass the payload at offset 16 and advance by one header plus the payload size. Those operations agree with exact draw_object_packet_VU1. Exact init_env_packet establishes the float field at offset 144.
- Eight builds including baseline and final source. Direct verification returns MISMATCH at 692/692 bytes with nine relocations, identical instruction differences and score 32. The local list-slot form kept the same score and the inline reference helper scored 48. The new exact draw_vertex_anim_object_one and shared files were left untouched.
