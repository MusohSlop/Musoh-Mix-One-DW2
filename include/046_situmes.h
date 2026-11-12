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
extern struct { unsigned char pad[0x3e94]; int stage; } maindata;
extern float get_height2(float *, float *, int, int);
extern void msSeOn(int, int, int, int, int);
extern void g_InitEvScheduler(void *, int);

#endif
