#ifndef DW2_046_SITUMES_H
#define DW2_046_SITUMES_H
/* situmes.c: battle situation messages and event triggers. */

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
    SituUnitData *data;
} SituGroup;

typedef struct SituUnit {
    unsigned char pad0[0x16], side;
    unsigned char pad17[0xf], kind;
    unsigned char pad27, type;
    unsigned char pad29[0x6b];
    float heading;
    unsigned char pad98[0x108];
    SituVector position;
    unsigned char tail[0x1330];
} SituUnit;

typedef struct SituEvent {
    SituVector position;
    float heading;
    int kind, side, mode, type;
} SituEvent;

extern SituUnit *unit_group;
extern unsigned char unit_data_table[256][7];
extern struct { unsigned char pad[2]; unsigned char event; unsigned char tail[2573]; } situation_data;
/* group_info[side][255]: one entry per field group (80 bytes). */
typedef struct SituGroupData {
    unsigned char pad0[6];
    unsigned char cell;             /* 0x06: field cell, x << 4 | y */
    unsigned char pad7[9];
    unsigned char state;            /* 0x10 */
} SituGroupData;

typedef struct SituGroupInfo {
    unsigned char pad0[0x1e];
    unsigned char map_x, map_y;     /* 0x1e */
    unsigned char pad20[0x10];
    unsigned char side;             /* 0x30 */
    unsigned char pad31[3];
    unsigned char index;            /* 0x34 */
    unsigned char unit;             /* 0x35 */
    unsigned char pad36[3];
    unsigned char hidden;           /* 0x39 */
    unsigned char army;             /* 0x3a */
    unsigned char pad3b[0x11];
    SituGroupData *data;            /* 0x4c */
} SituGroupInfo;

/* maindata.army[side][12] (656 bytes each). */
typedef struct SituArmy {
    unsigned char pad0[0x260];
    int appeared;                   /* 0x260 */
    int deadtime;                   /* 0x264 */
    unsigned char pad268[8];
    short flag;                     /* 0x270 */
    unsigned char inactive;         /* 0x272 */
    unsigned char pad273[5];
    int engaged;                    /* 0x278: bit per enemy army in battle */
    unsigned char pad27c[0x14];
} SituArmy;

extern struct {
    SituArmy army[2][12];
    unsigned char pad3d80[0xb8];
    unsigned char leader;           /* 0x3e38 */
    unsigned char pad3e39[0x5b];
    int stage;                      /* 0x3e94 */
} maindata;
extern SituGroupInfo group_info[2][255];
extern unsigned char field_wall_data[][33];
extern void scenario_kill_group_one(SituGroupInfo *group);
extern int rand(void);
extern float get_height2(float *, float *, int, int);
extern void msSeOn(int, int, int, int, int);
extern void g_InitEvScheduler(void *, int);

#endif
