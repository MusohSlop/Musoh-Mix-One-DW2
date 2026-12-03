#ifndef DW2_059_EVEFUNC_H
#define DW2_059_EVEFUNC_H
/* evefunc.c (059_evefunc.c): event helper functions. */

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

void sceVu0Normalize(float *dst, float *src);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void SetArrow(float *position, float *rotation, void *type);   /* PC (64-bit): the owner, a pointer (0 here) */
#else
void SetArrow(float *position, float *rotation, int type);
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the pobj pointer at 0x08 named (general_object_clip2's Gobject) */
typedef struct Gobj {
    struct Gobj *prev;                /* 0x00 */
    struct Gobj *next;                /* 0x04 */
    void *dw2_pobj;                   /* 0x08 */
    unsigned char pad0c[15];
    unsigned char type;               /* 0x1b */
    unsigned int flags;               /* 0x1c */
    sceVu0FVECTOR position;           /* 0x20 */
    sceVu0FVECTOR rotation;           /* 0x30 */
    float box[2][4];                  /* 0x40 */
    sceVu0FMATRIX matrix;             /* 0x60 */
} Gobj;
#else
typedef struct Gobj {
    struct Gobj *prev;                /* 0x00 */
    struct Gobj *next;                /* 0x04 */
    unsigned char pad08[19];
    unsigned char type;               /* 0x1b */
    unsigned int flags;               /* 0x1c */
    sceVu0FVECTOR position;           /* 0x20 */
    sceVu0FVECTOR rotation;           /* 0x30 */
    float box[2][4];                  /* 0x40 */
    sceVu0FMATRIX matrix;             /* 0x60 */
} Gobj;
#endif

extern Gobj *pGobjHead;

typedef struct EvStart {              /* event start record (argument of g_EventStartData) */
    sceVu0FVECTOR position;
    float angle;                      /* 0x10 */
    int stage;                        /* 0x14 -> name_stage */
    int mode;                         /* 0x18 */
    int kind;                         /* 0x1c */
} EvStart;

typedef struct EvStack {              /* pushed event record, 32 bytes */
    sceVu0FVECTOR position;
    float angle;                      /* 0x10 */
    int kind;                         /* 0x14 */
    int stage;                        /* 0x18 */
    int mode;                         /* 0x1c */
} EvStack;

typedef struct MotEveData {
    EvStack stack[10];                /* 0x000 */
    sceVu0FVECTOR position;           /* 0x140: current event origin */
    float light_save[5][4];           /* 0x150: colour 0..2, vector 2, ambient */
    float light_base;                 /* 0x1a0 */
    int light_reflect;                /* 0x1a4 */
    int light_count;                  /* 0x1a8 */
    float light_angle;                /* 0x1ac */
    unsigned char pad1b0[16];
    float ship_position[20][4];       /* 0x1c0 */
    float ship_scale[20];             /* 0x300 */
    float ship_angle[20];             /* 0x350 */
    Gobj *ship[20];                   /* 0x3a0 */
    struct Catapult {                 /* 0x3f0, 76 bytes each */
        int active;
        int pad04;
        int count;
        Gobj *base;
        Gobj *arm;
        float arm_angle;
        Gobj *bucket;
        float bucket_angle;
        Gobj *stone;
        float rot_x;
        float rot_y;
        float speed;
        int timer;
        int pad34[5];
        int launched;
    } catapult[7];
    struct SeFade {                   /* 0x604, 20 bytes each */
        int active;
        int frames;
        int count;
        unsigned char id;
        unsigned char start;
        unsigned char pan;
        unsigned char group;
        unsigned char volume;
        unsigned char target;
        unsigned char pad12[2];
    } se_fade[8];
    int bgm_fade;                     /* 0x6a4 */
    int bgm_count;                    /* 0x6a8 */
    int bgm_target;                   /* 0x6ac */
    int bgm_start;                    /* 0x6b0 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    unsigned char *dw2_cursor;        /* 0x6b4: the message text cursor (slot_E165's EventState) */
    unsigned char dw2_pad6b8[16];
#else
    unsigned char pad6b4[20];
#endif
    int stack_count;                  /* 0x6c8 */
    float angle;                      /* 0x6cc */
    int kind;                         /* 0x6d0 */
    int name_stage;                   /* 0x6d4 */
    int mode;                         /* 0x6d8 */
    unsigned char pad6dc[28];
    void *common_data[5];             /* 0x6f8 */
    void *stage_data[12];             /* 0x70c */
    void *common_file[23];            /* 0x73c */
    void *stage_file[12];             /* 0x798 */
    struct EventNameFile { int count; int offset[196]; int name[1]; } *name_file;  /* 0x7c8 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *dw2_p7cc;                   /* 0x7cc: a pointer (slot_D27's EventData27, slot_E420's mouth archive) */
#else
    unsigned char pad7cc[4];
#endif
    void *common_work;                /* 0x7d0 */
    int plcon_id[2];                  /* 0x7d4 */
    int plcon_on[2];                  /* 0x7dc */
    int nest;                         /* 0x7e4: if/else nesting level */
    int meteor_active;                /* 0x7e8 */
    unsigned char pad7ec[4];
    unsigned char else_flag[1];       /* 0x7f0, indexed by nest - 1 */
} MotEveData;

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct GifTag {
    u64 nloop:15, eop:1, pad:30, pre:1, prim:11, flg:2, nreg:4;
    u64 reg0:4, regs:60;
} GifTag;

typedef struct GourTexVertex {        /* RGBAQ, UV, XYZ2 */
    u64 rgba;
    unsigned short u, v;
    unsigned int pad;
    unsigned short x, y;
    unsigned int z;
} GourTexVertex;

typedef struct GourTex {              /* 128 bytes, filled by init_gourtex_tag */
    u64 head[4];
    GourTexVertex vertex[4];
} GourTex;

typedef struct MeteorData {           /* 208 bytes */
    unsigned int dma[4];
    GifTag giftag;
    u64 ad[6];
    GourTex tile;
} MeteorData;

typedef struct MeteorMger {
    sceVu0FVECTOR start;
    sceVu0FVECTOR end;
    sceVu0FVECTOR dir;
    float size;
    float speed;
    int count;
    float angle;
} MeteorMger;

extern MeteorData _sMeteorData[2];
extern MeteorMger _sMeteorMger;
extern u64 STAR01_TEX;
void init_gourtex_tag(GourTex *tile, u64 texture, int mode);

typedef struct EveObj {
    unsigned char pad[48];
    sceVu0FVECTOR position;           /* 0x30 */
} EveObj;

typedef struct EveFire {              /* argument of g_SetEffectFixFire and friends */
    sceVu0FVECTOR position;
    char *object[2];
    int counter;
} EveFire;

typedef struct EvrobRef { unsigned char pad[4304]; char *object[2]; } EvrobRef;
typedef struct EvrobInfo { unsigned char pad[12]; EvrobRef *ref; } EvrobInfo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot is its list node and the battle unit at 0x10 (0x20 on x86-64; unit_algo_one.c's
   Unit, include/dw2_listobj.h): the node's and the unit's pointers named, the unit's 0x90 16-aligned */
typedef struct Evrob {
    unsigned char pad[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_pad10[0x70];
    void *dw2_p80[5];
    EvrobInfo *info;                  /* 0x94 */
    void *dw2_p98;
    unsigned char dw2_pad9c[4];
    char dw2_aa0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad98[0x1b0 - 0xa0];
    sceVu0FVECTOR position;           /* 0x1b0 */
} Evrob;
#else
typedef struct Evrob {
    unsigned char pad[148];
    EvrobInfo *info;                  /* 0x94 */
    unsigned char pad98[280];
    sceVu0FVECTOR position;           /* 0x1b0 */
} Evrob;
#endif
extern Evrob *EvrobLiveID[];

/* Model block at Evrob+0x60 (only the fields used here). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the battle unit's frame (the unit's 0x50: 048_event.h's EvMotion), its pointers named */
typedef struct EvrobModel { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad[0x20];
    void *dw2_p20[6];
    struct EvrobModel *parent;        /* 0x38 */
    unsigned char pad3c[4];
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char dw2_pad40[4];
    float rot_y;                      /* 0x44 */
} EvrobModel;
#else
typedef struct EvrobModel {
    unsigned char pad[56];
    struct EvrobModel *parent;        /* 0x38 */
    unsigned char pad3c[8];
    float rot_y;                      /* 0x44 */
} EvrobModel;
#endif

typedef struct RunArc {
    int id;
    int count;
    float speed;
} RunArc;

extern RunArc _sRunArc[20];
/* Aim block at Evrob+0x10 (only the fields used here). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the battle unit (unit_algo_one.c's Unit), its pointers named and its 0x90 16-aligned; the unit at
   the robot's 0x20 and its frame at the robot's 0x70 on x86-64 (include/dw2_listobj.h) */
typedef struct EvrobAim { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad[0x70];
    void *dw2_p70[7];
    unsigned char dw2_pad8c[4];
    char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float base_x;                     /* 0x90 */
    float base_y;                     /* 0x94 */
    unsigned char pad98[120]; void *dw2_p110[3]; unsigned char dw2_pad98_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad98_120[220];
    void *dw2_p1fc;
    unsigned char dw2_pad200[0x1c];
    void *dw2_p21c;
    float aim_x;                      /* 0x220 */
    float aim_y;                      /* 0x224 */
    unsigned char pad228[8];
    float target_x;                   /* 0x230 */
    float target_y;                   /* 0x234 */
} EvrobAim;
#define EVROB_AIM(evrob) ((EvrobAim *)((char *)(evrob) + (__SIZEOF_POINTER__ == 8 ? 0x20 : 0x10)))
#define EVROB_MODEL(evrob) ((EvrobModel *)((char *)(evrob) + (__SIZEOF_POINTER__ == 8 ? 0x70 : 0x60)))
#else
typedef struct EvrobAim {
    unsigned char pad[144];
    float base_x;                     /* 0x90 */
    float base_y;                     /* 0x94 */
    unsigned char pad98[392];
    float aim_x;                      /* 0x220 */
    float aim_y;                      /* 0x224 */
    unsigned char pad228[8];
    float target_x;                   /* 0x230 */
    float target_y;                   /* 0x234 */
} EvrobAim;
#define EVROB_AIM(evrob) ((EvrobAim *)((char *)(evrob) + 0x10))
#define EVROB_MODEL(evrob) ((EvrobModel *)((char *)(evrob) + 0x60))
#endif

void g_InitEvSandSmoke0(void);
void g_InitEvSandSmoke1(void);
void g_InitEventPolyFog(int a, int b);
void g_InitEvBlast(void);
void g_StopEvBlast(void);
void g_InitStgEfctFire(void);
void g_SetEffectFirePillarBlowUp(EveFire *fire, int type);
void set_fire_ship(int index, int enable);
void start_event_fire_tent(int id);
void start_fire_gobject(int id);
void g_SetEffectSyokuFire(float *position);
void g_SetEffectFixFire(EveFire *fire);
void g_SetEffectPaperSoldier(float *position);
void _EventSetMeteor(short *pos, float *offset);
void effect_hit(float *position, float *direction);
int g_EventGetFinishFlag(void);
void g_EventSetFinishFlag(int flag);
short *g_EventSetIf(short *cmd);
short *g_EventSetElse(short *cmd);
void g_EventSetEndIf(short *cmd);
void g_EventShowShip(int type, int show, int create);
void g_EventMoveShip(int id, float speed);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void SetMobjEventFlag(int flag);   /* as defined */
#define SetMobjEventFlag(f) (SetMobjEventFlag)((unsigned char)(f))   /* the callers pass a byte */
#else
void SetMobjEventFlag(unsigned char flag);
#endif
void g_EventShowObject(int a, int b, int c);
void _SetCancelEventSpecial(short *cmd);
void msSeOff(int id);
void g_EventSoundStopID(short *cmd);
void kSndWrapBGMstop(void);
void event_flag_on(int id);
void event_flag_off(void);
void _EventMoveShipUnit(void);
int KPutsPlconClear(int id);
void init_sight_stage_range(void);
void SetCameraZAng(float angle);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void init_splash_ship_table(void *mode);   /* PC (64-bit): the splash table's address (0: none) */
#else
void init_splash_ship_table(int mode);
#endif
void SetAmbient(float *color);
void g_StopStgEfctAllSE(void);
void msSeAllOff(void);
extern int g_bEventNow;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event scheduler (a cont-list object: include/dw2_listobj.h), its list node's pointers named
   and its data 16-aligned at 0x20 on x86-64 */
typedef struct EventScript {
    unsigned char pad[8];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned short frame;             /* 0x10 */
    unsigned short wait;              /* 0x12 */
    unsigned char pad14[72];
    short *cmd;                       /* 0x5c */
} EventScript;
#else
typedef struct EventScript {
    unsigned char pad[16];
    unsigned short frame;             /* 0x10 */
    unsigned short wait;              /* 0x12 */
    unsigned char pad14[72];
    short *cmd;                       /* 0x5c */
} EventScript;
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a frame packet keeps 32 bytes (gVif1Packet[2], whose other views are 32-byte arrays); the port uses
   its first three pointers (port/src/draw2d.c d2_packet_init) */
typedef struct sceVif1Packet { unsigned int *pBase; unsigned int *pCur; unsigned int pad[__SIZEOF_POINTER__ == 8 ? 4 : 6]; } sceVif1Packet;
#else
typedef struct sceVif1Packet { unsigned int *pBase; unsigned int *pCur; unsigned int pad[6]; } sceVif1Packet;
#endif
extern sceVif1Packet gVif1Packet[];
extern sceVu0FMATRIX GsWSMATRIX;
void sceVif1PkRef(sceVif1Packet *packet, void *address, unsigned int size, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceVu0DivVectorXYZ(float *dst, float *src, float q);
int fptosi(float value);

void sceVu0MulMatrix(sceVu0FMATRIX dst, sceVu0FMATRIX a, sceVu0FMATRIX b);
void sceVu0ApplyMatrix(float *dst, sceVu0FMATRIX m, float *src);
void effect_hit_light(float *position, float *direction);

extern MotEveData _sMotEveData;

void set_light_vector(int index, float *vector);
void set_light_color(int index, float *color);
void incdec_light_cof(int flag, float *cof);
int rand(void);
void set_splash_ship(int index, int enable);

static __inline__ float eve_normalize_angle(float angle)
{
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle <= -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

static __inline__ float eve_wrap_angle(float angle)
{
    float result;

    if (angle > 3.1415927410125732f) {
        result = angle - 6.2831854820251465f;
    } else if (angle <= -3.1415927410125732f) {
        result = angle + 6.2831854820251465f;
    } else {
        result = angle;
    }
    return result;
}

#ifdef DW2_EE_MACROS_H
extern float get_height2(float *position, float *normal, int *ground, int mode);

/* Body of _EventSetCommonData, also expanded in g_EventCheckStack and g_EventStartData. */
static __inline__ void eve_set_common(EvStart *data)
{
    sceVu0FVECTOR normal;
    int ground;

    _sMotEveData.kind = data->kind;
    _sMotEveData.angle = data->angle;
    _sMotEveData.name_stage = data->stage;
    _sMotEveData.mode = data->mode;
    ee_copy16(_sMotEveData.position, data->position);
    _sMotEveData.position[1] = get_height2(_sMotEveData.position, normal, &ground, 1);
}
#endif

#endif
