#ifndef DW2_FIELD_SLOTS_H
#define DW2_FIELD_SLOTS_H
/* field_slots.h: the field's group slots (016_comalgo's unit_group: 9 soldiers each).

   On the PS2 a battle has 145 of them: 0-143 for the groups nearest the player (within 5 map blocks), 144 the
   player's own, and 145 stands for "not on the field". A group's slot is kept in bytes: the group's record
   (group_info, byte 0x35), each of its soldiers (byte 0x1b), every soldier fighting it (its enemy, byte 0x19), the
   groups' snapshots (enemy_for_check) and a few more. The groups further away are kept as markers on the map and
   fight in a simplified way (group_algo), so they appear and vanish as the player moves.

   PC: EVERY UNIT DRAWN (a Modifications switch) puts every group of a battle loaded while it is on onto the field:
   up to DW2_FIELD_MAX slots, more than a byte holds (276 groups live at once in the US Free Mode battle of the
   tests, 330 on the soak's stage). A slot is then a number of up to 16 bits: its low byte where the game keeps it,
   its high byte at the same offset in a shadow of that memory (port/src/field_slots.c), read and written through
   DW2_SLOT and DW2_SLOT_SET. Only slots whose low byte is 0-143 are given (4 x 144 of them: 0-143, 256-399, 512-655,
   768-911), so the game's tests of a slot byte alone (== 145, < 145, >= 145, <= 144: on the field or not, the
   player's) keep their meaning and need no change; what stores, copies or indexes with a slot does. Without the
   switch the battle has the PS2's 145 slots, DW2_SLOT is the byte and DW2_SLOT_SET stores the byte, and the game
   runs as on the PS2. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define DW2_FIELD_MAX 912u
#ifdef __cplusplus
extern "C" {                                 /* (a legacy unit in C++: the port file is C) */
#endif
extern int dw2_field_slots;                 /* 145, or DW2_FIELD_MAX in a battle with every group on the field */
#define DW2_FIELD_SLOTS dw2_field_slots
#define DW2_FIELD_WIDE (dw2_field_slots > 145)
unsigned char *dw2_field_hi(const void *at);                    /* the shadow byte of a slot's low byte */
/* (a byte of 144 or more is the player's slot, "none" (145) or no slot: the byte alone, whatever high byte an
   earlier slot left beside it, so a slot made "none" by storing 145 in its byte reads 145) */
static __inline__ unsigned int dw2_slot_get(const unsigned char *at)
{
    return DW2_FIELD_WIDE && *at < 144 ? *at | (unsigned int)*dw2_field_hi(at) << 8 : *at;
}
static __inline__ void dw2_slot_set(unsigned char *at, unsigned int v)
{
    *at = (unsigned char)v;
    if (DW2_FIELD_WIDE)
        *dw2_field_hi(at) = (unsigned char)(v >> 8);
}
/* a slot kept in the byte LV (a member of a game record): its value, and a new one */
#define DW2_SLOT(lv) dw2_slot_get((const unsigned char *)&(lv))
#define DW2_SLOT_SET(lv, v) dw2_slot_set((unsigned char *)&(lv), (unsigned int)(v))
/* a whole slot (DW2_SLOT's value) on the field, not 145 ("none"): the PS2's `x < 145` */
#define DW2_ON_FIELD(x) (((unsigned int)(x) & 0xffu) < 145u)
#define DW2_OFF_FIELD(x) (!DW2_ON_FIELD(x))
/* a slot not given to a group from the map (the player's 144, and every one whose low byte is 144 or more): the
   free-slot searches go 0..DW2_FIELD_SLOTS-1 and skip these (the PS2's search: 0..143) */
#define DW2_SLOT_KEPT(k) (((unsigned int)(k) & 0xffu) >= 144u)
/* init_comalgo / load_comalgo: unit_group's memory, EACH bytes a slot (the game's heap, or the big block), and
   the battle's number of slots; end_comalgo: give it back */
void *dw2_field_open(unsigned int each);
void dw2_field_close(void *unit_group);
/* the stage's events go by where the PS2 would have the group (a group_info record, its slot byte SLOT): not on
   the field, or, with every group on the field, further than the PS2 brings groups onto it (slot_D479.c) */
int dw2_ps2_near(void *group);
#define DW2_PS2_OFF_FIELD(group, slot) ((slot) == 145 || (DW2_FIELD_WIDE && !dw2_ps2_near(group)))
#ifdef __cplusplus
}
#endif
#else
/* the PS2: the byte (a unit's text with these preprocesses as the PS2's) */
#define DW2_SLOT(lv) (lv)
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#define DW2_ON_FIELD(x) ((x) < 145)
#define DW2_OFF_FIELD(x) ((x) >= 145)
#define DW2_PS2_OFF_FIELD(group, slot) ((slot) == 145)
#endif
#endif
