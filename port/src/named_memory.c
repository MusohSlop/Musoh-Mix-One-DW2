/* port/src/named_memory.c: the memory the PS2 program uses at fixed addresses, as named memory of the PC build
   (native plan Step 9.2; docs/pc_port/native/memory/). The scratchpad is not mapped on the PC.

   The scratchpad (16 KB at 0x70000000):
   * The frame parity word (0x70003ffc): dw2_frame_parity, port/src/frame_parity.c.
   * The stage clipper's draw-link list (include/037_stageclp.h, from 0x70000000): dw2_stage_link_start.
   * The two sides' group snapshots of move_comalgo (enemy_for_check_org, a data word of 016_comalgo that holds
     0x70000000 on the PS2): dw2_enemy_check. 2 x 255 entries of 16 bytes; player_algo reads the second side's
     at +0xff0. On the PS2 the stage clipper's list shares those bytes; the PC has kept them apart since lane
     native-memory moved the list, and nothing reads a snapshot before move_comalgo writes it.

   (The frame's four packet buffers, gPacket and gVif1Packet at PS2 RAM 0x100000..0x200000 (set_main_callback),
   stay in the window until render.c no longer masks a sent packet's address to 28 bits: lane native-lists.) */

/* the snapshots: 8160 bytes, a port object's BSS (after every game object's, so no game address moves) */
unsigned char dw2_enemy_check[2 * 255 * 16] __attribute__((aligned(16)));

void *dw2_big_alloc(unsigned int size);

/* The stage clipper's draw-link list: room for 441 nodes, the last one the node that starts at 0x70002260 on the
   PS2. */
struct StageLink;
struct StageLink *dw2_stage_link_last;
struct StageLink *dw2_stage_link_start(unsigned int node_size)
{
    static char *links;
    if (!links) {
        links = dw2_big_alloc(441 * node_size);
        dw2_stage_link_last = (struct StageLink *)(links + 440 * node_size);
    }
    return (struct StageLink *)links;
}

