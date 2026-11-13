#ifndef DW2_060_BRIEFING_H
#define DW2_060_BRIEFING_H
/* briefing.c: pre-battle briefing screen. Only the fields used so far are named. */
typedef struct BriefingBuf {
    unsigned char pad0[0x62f0];
    float camera[4];            /* 0x62f0: distance, height, angle */
    float target[4];            /* 0x6300 */
    unsigned char pad6310[0x6618 - 0x6310];
    int mode6618;               /* 0x6618 */
    unsigned char pad661c[0x6628 - 0x661c];
    int stage6628;              /* 0x6628 */
    unsigned char pad662c[0x66a8 - 0x662c];
    int leader[2];              /* 0x66a8 */
    int player;                 /* 0x66b0 */
    unsigned char pad66b4[0x6720 - 0x66b4];
    int state[24];              /* 0x6720: per-general marker */
} BriefingBuf;

extern BriefingBuf *brbuf;

typedef struct KyotenPos {
    int x, z;
} KyotenPos;

typedef float BfVec4[4] __attribute__((aligned(16)));
extern unsigned char field_wall_data[33][33];
extern float bf_obj_dir[8];
extern BfVec4 bf_light0, bf_light1, bf_light2;   /* briefing.c statics */
extern float g_get_smallmap_height(int kind, float x, float z);
extern void ScaleMatrix(float m[4][4], float *scale);
extern void sceVu0RotMatrix(float m0[4][4], float m1[4][4], float *rot);
extern void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float *tv);
extern void sceVu0NormalLightMatrix(float m[4][4], float *l0, float *l1, float *l2);
extern void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4]);

extern int check_on_game(int side, int general);
extern void SetCameraPos(float *position);
extern void SetCameraInt(float *target);
extern void SetView(void);
extern void make_stage_clip_matrix(void);
#ifdef DW2_EE_MACROS_H
/* Body of g_set_Matrix (0x2aa860); g_set_objMatrix expands it inline. */
static __inline__ void bri_set_matrix(float m[4][4], float *rot, float *trans, float scale)
{
    float s[4];

    ee_unit_matrix(m);
    s[0] = scale;
    s[1] = scale;
    s[2] = scale;
    s[3] = 1.0f;
    ScaleMatrix(m, s);
    sceVu0RotMatrix(m, m, rot);
    sceVu0TransMatrix(m, m, trans);
}

#endif

#endif
