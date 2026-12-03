#ifndef DW2_046_SITUMES_H
#define DW2_046_SITUMES_H
/* situmes.c: battle situation messages and event triggers. */
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"                /* DW2_MAIN_UNIT: maindata's word at 0x3e30 */
#define SITU_PLAYER DW2_MAIN_UNIT(SituUnit, maindata.dw2_player_off)    /* the PS2 text's maindata.player */
#endif
/* Region differences (US = SLUS_200.79). The US frees KPuts handles at 128 instead of 256, has one
   stage more before the event stage, keeps 3 saved messages, moved the officer name and message
   text out of situation_data (which init_situation restores from a stage save), and reorders a
   few scenario flags. */
#if DW2_REGION >= DW2_REGION_US
#define SITU_NO_TEXT          128
#define SITU_EVENT_STAGE      7     /* maindata.stage: event mode 1 plays as mode 2 */
#define SITU_SAVES            3
#define SITU_DATA_ALIGN       __attribute__((aligned(8)))   /* restored by struct copy (ld/sd) */
#define SITU_NAME             situ_name_work
#define SITU_TEXT             situ_message_work
#define SITU_GI_DEAD_MES      156   /* JP shows 139, Sekiheki Go's message */
#define SITU_GI_POWER_FLAG    7
#define SITU_GO_POWER_FLAG    11
#define SITU_KANTO_POWER_FLAG 17
#else
#define SITU_NO_TEXT          256
#define SITU_EVENT_STAGE      6
#define SITU_SAVES            4
#define SITU_DATA_ALIGN
#define SITU_NAME             situation_data.name
#define SITU_TEXT             situation_data.text
#define SITU_GI_DEAD_MES      139
#define SITU_GI_POWER_FLAG    6
#define SITU_GO_POWER_FLAG    10
#define SITU_KANTO_POWER_FLAG 16
#endif
#define SITU_NO_WINDOW        (0x40000 | SITU_NO_TEXT)   /* seat 4, no text */

typedef unsigned int u128 __attribute__((mode(TI)));
typedef union { u128 quad; float axis[4]; } SituVector;

typedef struct SituUnitData {
    unsigned char pad0[0xa], kind;
    unsigned char padb[6], side;
} SituUnitData;

typedef struct SituGroup {
    float x, z;
    unsigned char pad8[0x10];
    float heading;
    unsigned char pad1c[0x19], unit;
    unsigned char pad36[0x16];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(SituUnitData) data;
#else
    SituUnitData *data;
#endif
} SituGroup;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct SituUnit { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[8];
    unsigned char cell_x;           /* 0x08: map cell of the unit */
    signed char cell_y;             /* 0x09 */
    unsigned char pada[0xc], side;
    unsigned char pad17[0xf], kind;
    unsigned char pad27, type;
    unsigned char pad29[7];
    unsigned short kills;           /* 0x30 */
    unsigned char pad32[62]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_pad32_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad32_90[4];
    float heading;
    unsigned char pad98[120]; void *dw2_p110[3]; unsigned char dw2_pad98_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad98_120[128];
    SituVector position;
    unsigned char tail[76]; void *dw2_p1fc; unsigned char dw2_tail_200[28]; void *dw2_p21c; unsigned char dw2_tail_220[160]; void *dw2_p2c0; void *dw2_p2c4; void *dw2_p2c8; void *dw2_p2cc; void *dw2_p2d0; void *dw2_p2d4; void *dw2_p2d8; unsigned char dw2_tail_2dc[4]; char dw2_a2e0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_2e0[128]; void *dw2_p360[3]; unsigned char dw2_dw2_tail_2e0_36c[4]; char dw2_a370[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_2e0_370[128]; char dw2_a3f0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_3f0[92]; void *dw2_p44c; unsigned char dw2_tail_450[28]; void *dw2_p46c; unsigned char dw2_tail_470[160]; void *dw2_p510; void *dw2_p514; void *dw2_p518; void *dw2_p51c; void *dw2_p520; void *dw2_p524; void *dw2_p528; unsigned char dw2_tail_52c[4]; char dw2_a530[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_530[128]; void *dw2_p5b0[3]; unsigned char dw2_dw2_tail_530_5bc[4]; char dw2_a5c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_530_5c0[128]; char dw2_a640[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_640[92]; void *dw2_p69c; unsigned char dw2_tail_6a0[28]; void *dw2_p6bc; unsigned char dw2_tail_6c0[160]; void *dw2_p760; void *dw2_p764; void *dw2_p768; void *dw2_p76c; void *dw2_p770; void *dw2_p774; void *dw2_p778; unsigned char dw2_tail_77c[4]; char dw2_a780[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_780[128]; void *dw2_p800[3]; unsigned char dw2_dw2_tail_780_80c[4]; char dw2_a810[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_780_810[128]; char dw2_a890[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_890[92]; void *dw2_p8ec; unsigned char dw2_tail_8f0[28]; void *dw2_p90c; unsigned char dw2_tail_910[160]; void *dw2_p9b0; void *dw2_p9b4; void *dw2_p9b8; void *dw2_p9bc; void *dw2_p9c0; void *dw2_p9c4; void *dw2_p9c8; unsigned char dw2_tail_9cc[4]; char dw2_a9d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_9d0[128]; void *dw2_pa50[3]; unsigned char dw2_dw2_tail_9d0_a5c[4]; char dw2_aa60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_9d0_a60[128]; char dw2_aae0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_ae0[92]; void *dw2_pb3c; unsigned char dw2_tail_b40[28]; void *dw2_pb5c; unsigned char dw2_tail_b60[160]; void *dw2_pc00; void *dw2_pc04; void *dw2_pc08; void *dw2_pc0c; void *dw2_pc10; void *dw2_pc14; void *dw2_pc18; unsigned char dw2_tail_c1c[4]; char dw2_ac20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_c20[128]; void *dw2_pca0[3]; unsigned char dw2_dw2_tail_c20_cac[4]; char dw2_acb0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_c20_cb0[128]; char dw2_ad30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_d30[92]; void *dw2_pd8c; unsigned char dw2_tail_d90[28]; void *dw2_pdac; unsigned char dw2_tail_db0[160]; void *dw2_pe50; void *dw2_pe54; void *dw2_pe58; void *dw2_pe5c; void *dw2_pe60; void *dw2_pe64; void *dw2_pe68; unsigned char dw2_tail_e6c[4]; char dw2_ae70[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_e70[128]; void *dw2_pef0[3]; unsigned char dw2_dw2_tail_e70_efc[4]; char dw2_af00[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_e70_f00[128]; char dw2_af80[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_f80[92]; void *dw2_pfdc; unsigned char dw2_tail_fe0[28]; void *dw2_pffc; unsigned char dw2_tail_1000[160]; void *dw2_p10a0; void *dw2_p10a4; void *dw2_p10a8; void *dw2_p10ac; void *dw2_p10b0; void *dw2_p10b4; void *dw2_p10b8; unsigned char dw2_tail_10bc[4]; char dw2_a10c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_10c0[128]; void *dw2_p1140[3]; unsigned char dw2_dw2_tail_10c0_114c[4]; char dw2_a1150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_10c0_1150[128]; char dw2_a11d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_11d0[92]; void *dw2_p122c; unsigned char dw2_tail_1230[28]; void *dw2_p124c; unsigned char dw2_tail_1250[160]; void *dw2_p12f0; void *dw2_p12f4; void *dw2_p12f8; void *dw2_p12fc; void *dw2_p1300; void *dw2_p1304; void *dw2_p1308; unsigned char dw2_tail_130c[4]; char dw2_a1310[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1310[128]; void *dw2_p1390[3]; unsigned char dw2_dw2_tail_1310_139c[4]; char dw2_a13a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_tail_1310_13a0[128]; char dw2_a1420[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_tail_1420[92]; void *dw2_p147c; unsigned char dw2_tail_1480[28]; void *dw2_p149c; unsigned char dw2_tail_14a0[60]; void *dw2_p14dc;
} SituUnit;
#else
typedef struct SituUnit {
    unsigned char pad0[8];
    unsigned char cell_x;           /* 0x08: map cell of the unit */
    signed char cell_y;             /* 0x09 */
    unsigned char pada[0xc], side;
    unsigned char pad17[0xf], kind;
    unsigned char pad27, type;
    unsigned char pad29[7];
    unsigned short kills;           /* 0x30 */
    unsigned char pad32[0x62];
    float heading;
    unsigned char pad98[0x108];
    SituVector position;
    unsigned char tail[0x1330];
} SituUnit;
#endif

typedef struct SituEvent {
    SituVector position;
    float heading;
    int kind, side, mode, type;
} SituEvent;

extern SituUnit *unit_group;
extern unsigned char unit_data_table[256][7];
typedef struct SituPoint { float x, z; } SituPoint;

typedef struct SituData {
    unsigned char state;            /* 0x000 */
    unsigned char pad1;
    unsigned char event;            /* 0x002 */
    unsigned char pad3;
    int show;                       /* 0x004: frames the current message stays up */
    int interval;                   /* 0x008 */
    unsigned char active;           /* 0x00c */
    unsigned char count;            /* 0x00d: queued messages */
    short id[32];                   /* 0x00e */
    unsigned char kind[32];         /* 0x04e */
    unsigned char pad6e[2];
    int timer[32];                  /* 0x070 */
    SituPoint point[32][8];         /* 0x0f0: map positions per message */
    int points;                     /* 0x8f0: positions of the last message */
    int last;                       /* 0x8f4: id of the last message shown */
#if DW2_REGION < DW2_REGION_US
    char name[0x18];                /* 0x8f8: officer name for the text */
    char text[0x100];               /* 0x910: formatted message */
#endif
} SITU_DATA_ALIGN SituData;         /* JP 0xa10, US 0x8f8 */
extern SituData situation_data;
#if DW2_REGION >= DW2_REGION_US
extern char situ_name_work[0x18];   /* US 0x465ca0 */
extern char situ_message_work[];   /* US 0x465cb8 */
#endif

/* Queue one situation message; inlined at every call site in the original. */
static __inline__ void situ_push_message(int id, int kind, int timer, float x, float z)
{
    if (situation_data.count < 32) {
        situation_data.id[situation_data.count] = id;
        situation_data.kind[situation_data.count] = kind;
        situation_data.timer[situation_data.count] = timer;
        situation_data.points = 1;
        situation_data.point[situation_data.count][0].x = x;
        situation_data.point[situation_data.count][0].z = z;
        situation_data.count++;
    }
}

/* Same, returning the queue index (0 when full) for situ_push_point (set_situation_data). */
static __inline__ int situ_push_message_index(int id, int kind, int timer, float x, float z)
{
    int index;
    if (situation_data.count >= 32)
        return 0;
    situation_data.id[situation_data.count] = id;
    situation_data.kind[situation_data.count] = kind;
    situation_data.timer[situation_data.count] = timer;
    situation_data.points = 1;
    situation_data.point[situation_data.count][0].x = x;
    situation_data.point[situation_data.count][0].z = z;
    index = situation_data.count;
    situation_data.count++;
    return index;
}

/* Add one more map position to message `index` (set_situation_data_pos). */
static __inline__ void situ_push_point(int index, float x, float z)
{
    situation_data.point[index][situation_data.points].x = x;
    situation_data.point[index][situation_data.points].z = z;
    situation_data.points++;
}
/* group_info[side][255]: one entry per field group (80 bytes). */
typedef struct SituGroupData {
    unsigned char pad0[5];
    unsigned char order;            /* 0x05: current order of the group */
    unsigned char cell;             /* 0x06: field cell, x << 4 | y */
    unsigned char pad7[3];
    unsigned char name;             /* 0x0a: message kind of the group */
    unsigned char padb[4];
    unsigned char parent;           /* 0x0f: index of the group this one follows */
    unsigned char state;            /* 0x10 */
    unsigned char rank;             /* 0x11 */
    unsigned char kind;             /* 0x12 */
    unsigned char appear;           /* 0x13: appearance trigger id */
    unsigned char pad14;
    unsigned char guard;            /* 0x15 */
    unsigned char pad16[2];
    unsigned short hold;            /* 0x18 */
} SituGroupData;

typedef struct SituGroupInfo {
    float x, z;                     /* 0x00 */
    unsigned char pad8[8];
    unsigned long long pad10;       /* 0x10: 64-bit member, the struct is 8-aligned */
    unsigned char pad18[6];
    unsigned char map_x, map_y;     /* 0x1e */
    unsigned char pad20[2];
    unsigned char goal_x, goal_y;   /* 0x22 */
    unsigned char pad24[2];
    unsigned char soldiers;         /* 0x26 */
    unsigned char goal_bit;         /* 0x27 */
    unsigned char pad28[2];
    unsigned short count2a;         /* 0x2a: cleared when the group is killed */
    unsigned short count2c;         /* 0x2c */
    unsigned short wait;            /* 0x2e */
    unsigned char side;             /* 0x30 */
    unsigned char mode;             /* 0x31 */
    unsigned char alert;            /* 0x32 */
    unsigned char pad33;
    unsigned char index;            /* 0x34 */
    unsigned char unit;             /* 0x35 */
    unsigned char pad36[3];
    unsigned char hidden;           /* 0x39 */
    unsigned char army;             /* 0x3a */
    unsigned char pad3b[0x11];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(SituGroupData) data;            /* 0x4c */
#else
    SituGroupData *data;            /* 0x4c */
#endif
} SituGroupInfo;

/* Give a group a new order (inlined at every call site in the original). The parameter is
   unsigned int: a negative argument (orders >= 0x80, e.g. -86 for 0xaa) stays a non-canonical
   SImode constant and is materialised with lui 0xffff / ori, as in the original. */
static __inline__ void situ_change_order(SituGroupInfo *group, unsigned int order)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL(group->data)->order = order;
#else
    group->data->order = order;
#endif
    group->alert = 0;
}

/* maindata.army[side][12] (656 bytes each). */
typedef struct SituArmy {
    unsigned char pad0[0x258];
    int leader;                     /* 0x258: group_info index of the leader */
    unsigned char pad25c[4];
    int appeared;                   /* 0x260 */
    int deadtime;                   /* 0x264 */
    unsigned char pad268[8];
    short flag;                     /* 0x270 */
    unsigned char inactive;         /* 0x272 */
    unsigned char state;            /* 0x273 */
    int contact;                    /* 0x274 */
    int engaged;                    /* 0x278: bit per enemy army in battle */
    unsigned char pad27c[0x14];
} SituArmy;

extern struct {
    SituArmy army[2][12];
    unsigned char pad3d80[0xb0];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int dw2_player_off;             /* 0x3e30: the player's unit, its offset from unit_group (DW2_MAIN_UNIT) */
#else
    SituUnit *player;               /* 0x3e30 */
#endif
    unsigned char result;           /* 0x3e34: 1 = scenario cleared */
    unsigned char escape;           /* 0x3e35 */
    unsigned char retreat;          /* 0x3e36 */
    unsigned char pad3e37;
    unsigned char leader;           /* 0x3e38 */
    unsigned char pad3e39;
    unsigned short isolation_timer; /* 0x3e3a */
    unsigned char pad3e3c[0x24];
    unsigned char alive[2];         /* 0x3e60: armies with a living leader */
    unsigned char rivals[2];        /* 0x3e62: living named officers, per side */
    int time;                       /* 0x3e64 */
    unsigned char pad3e68[0x28];
    unsigned char map;              /* 0x3e90 */
    unsigned char mode;             /* 0x3e91 */
    unsigned char pad3e92[2];
    int stage;                      /* 0x3e94 */
    int area;                       /* 0x3e98 */
} maindata;
extern SituGroupInfo group_info[2][255];

/* Army entry of a side (inlined at the call sites in the original: it makes the
   index product come before the maindata base in the address sum). */
static __inline__ SituArmy *situ_army(int side, int army)
{
    return &maindata.army[side][army];
}

typedef struct SituMapInfo {
    unsigned char visit[2];         /* 0x00 */
    unsigned char pad2[6];
    signed char groups[2];          /* 0x08 */
    unsigned char units[2];         /* 0x0a */
    int goals;                      /* 0x0c */
} SituMapInfo;
extern SituMapInfo map_info[256];
extern unsigned char field_wall_data[][33];
extern void scenario_kill_group_one(SituGroupInfo *group);
extern int rand(void);
extern int check_dead_for_leader(SituGroupInfo *group);
extern int check_dead_for_leader_down(SituGroupInfo *group);
extern void change_army_morale(int side, int army, int amount);
extern int get_rand_army(int side, int army);
extern void change_total_morale(int side, int amount);
extern int check_leader_killed_player(SituGroupInfo *group);
extern unsigned char char_homeland[];
extern void change_to_army_morale(int side, int army, int morale);
extern int check_leader_ride_horse(SituGroupInfo *group);

/* Doors of the current map (algo_buff.door). */
typedef struct SituDoor {
    unsigned char area;             /* +0: maindata.area the door belongs to */
    unsigned char pad1;
    unsigned char x, y;             /* +2: field_wall_data cell */
    unsigned char pad4;
    unsigned char event;            /* +5: mobj event flag - 10 */
} SituDoor;
typedef struct SituDoorInfo {
    unsigned char pad0[2];
    unsigned char num;              /* 0x02 */
    unsigned char pad3[25];
    SituDoor door[1];               /* 0x1c */
} SituDoorInfo;

/* algo_buff scenario flags (each event fires once). */
extern struct {
    unsigned char pad0[4];
    int time;                       /* 0x04: maindata.time of the last scenario step */
    unsigned char pad8[5];
    unsigned char stop;             /* 0x0d */
    unsigned char pade[2];
    unsigned char flag[44];         /* 0x10 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(struct SituDoorInfo) door;      /* 0x3c */
#else
    struct SituDoorInfo *door;      /* 0x3c */
#endif
} __attribute__((aligned(8))) algo_buff;   /* 8-aligned: adjacent flag tests merge into ld */

typedef struct SituPlayer {
    unsigned char pad0[0xc];
    short life;                     /* 0x0c */
    unsigned char pade[2];
    short life_max;                 /* 0x10 */
    unsigned char pad12[0x13];
    unsigned char mes_timer;        /* 0x25 */
} SituPlayer;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern float get_height2(float *, float *, void *, int);   /* PC (64-bit): the ground out-pointer (0 here) */
#else
extern float get_height2(float *, float *, int, int);
#endif
extern void msSeOn(int, int, int, int, int);
extern void g_InitEvScheduler(void *, int);

#endif
