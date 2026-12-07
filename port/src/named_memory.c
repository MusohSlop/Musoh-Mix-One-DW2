/* port/src/named_memory.c: the memory the PS2 program uses at fixed addresses, as named memory of the PC build
   (native plan Step 9.2; docs/pc_port/native/memory/). The scratchpad is not mapped on the PC.

   The scratchpad (16 KB at 0x70000000):
   * The frame parity word (0x70003ffc): dw2_frame_parity, port/src/frame_parity.c.
   * The stage clipper's draw-link list (include/037_stageclp.h, from 0x70000000): dw2_stage_link_start.
   * The two sides' group snapshots of move_comalgo (enemy_for_check_org, a data word of 016_comalgo that holds
     0x70000000 on the PS2): dw2_enemy_check. 2 x 255 entries of 16 bytes; player_algo reads the second side's
     at +0xff0. On the PS2 the stage clipper's list shares those bytes; the PC has kept them apart since lane
     native-memory moved the list, and nothing reads a snapshot before move_comalgo writes it.

   The frame's four packet buffers (gPacket and gVif1Packet at PS2 RAM 0x100000..0x200000, set_main_callback): one
   1 MB block of port memory, each buffer at its PS2 offset in it (dw2_packet_buffer). The game reserves room in
   them for the natives' job data and fills it; the renderer names a packet by its whole address (render.c). The
   tick digest hashes a pointer into the block as the PS2 address it stands for (dw2_packet_canon). */

/* the snapshots: 8160 bytes, a port object's BSS (after every game object's, so no game address moves) */
unsigned char dw2_enemy_check[2 * 255 * 16] __attribute__((aligned(16)));

#include "pc_mods.h"                   /* MOD(NO_FOG): the stage clipper's list (below) */

void *dw2_big_alloc(unsigned int size);

/* the frame's packet buffers: PS2 RAM 0x100000..0x200000 as port memory */
static char *packet_block;
void *dw2_packet_buffer(unsigned int ps2)
{
    if (!packet_block)
        packet_block = dw2_big_alloc(0x100000u);
    return packet_block + (ps2 - 0x100000u);
}

/* The stage clipper's draw-link list: room for 441 nodes, the last one the node that starts at 0x70002260 on the
   PS2. */
struct StageLink;
struct StageLink *dw2_stage_link_last;
static char *links;
static unsigned int links_size;
/* While DRAW DISTANCE or NO FOG reaches past the PS2's range (mods.c), the stage draws more blocks and objects than
   441 links hold between two flushes, and a flush leaves StLink 0 where water_object_clip2 writes next: those
   frames take a list of FAR_LINKS from another block, chosen where a list starts (a frame's start or a flush). */
#define FAR_LINKS 32768u
static char *far_links;
static unsigned int far_size;
extern int dw2_mod_far;                       /* mods.c */
struct StageLink *dw2_stage_link_start(unsigned int node_size)
{
    if (!links) {
        links_size = 441 * node_size;
        links = dw2_big_alloc(links_size);
        dw2_stage_link_last = (struct StageLink *)(links + 440 * node_size);
    }
    if (dw2_mod_far || MOD(NO_FOG)) {
        if (!far_links) {
            far_size = FAR_LINKS * node_size;
            far_links = dw2_big_alloc(far_size);
        }
        dw2_stage_link_last = (struct StageLink *)(far_links + (FAR_LINKS - 1) * node_size);
        return (struct StageLink *)far_links;
    }
    dw2_stage_link_last = (struct StageLink *)(links + 440 * node_size);
    return (struct StageLink *)links;
}

/* a word of the game's state that points into the packet block or the stage clipper's list, as the PS2 address it
   stands for (the digest's canonical words, heap.c dw2_canon_word); 0 if it points into neither. Both blocks are
   anonymous memory at whatever address the system gives: hashed raw, a pointer into the list (the units keep their
   draw links) made the digest differ between two runs of one program (2026-12-03: the soak's windows 244 ticks
   apart, a stretch of the soak in lane native-blur's runs). */
unsigned int dw2_packet_canon(__UINTPTR_TYPE__ w)
{
    if (packet_block && w - (__UINTPTR_TYPE__)packet_block < 0x100000u)
        return (unsigned int)(w - (__UINTPTR_TYPE__)packet_block) + 0x100000u;
    if (links && w - (__UINTPTR_TYPE__)links < links_size)
        return (unsigned int)(w - (__UINTPTR_TYPE__)links) + 0x70000000u;
    if (far_links && w - (__UINTPTR_TYPE__)far_links < far_size)
        return (unsigned int)(w - (__UINTPTR_TYPE__)far_links) + 0x70000000u;
    return 0;
}

