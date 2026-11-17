#ifndef DW2_060_BRIEFING_H
#define DW2_060_BRIEFING_H
/* briefing.c: pre-battle briefing screen. Only the fields used so far are named. */
typedef struct BriefingBuf {
    unsigned char pad0[0x62f0];
    float camera[4], target[4], saved_camera[4], saved_target[4];
    float from_camera[4], from_target[4], to_camera[4], to_target[4];
    float event_position[4][4]; /* 0x6370 */
    short frame_rect[4][4];     /* 0x63b0 */
    short frame_color[4];       /* 0x63d0 */
    unsigned char gap63d8[0x6458 - 0x63d8];
    void *event_data[4];        /* 0x6458 */
    unsigned char gap6468[0x6540 - 0x6468];
    float object_scale[54];     /* 0x6540 */
    int mode6618; /* 0x6618 */
    int time; /* 0x661c */
    int menu_count; /* 0x6620 */
    int game; /* 0x6624 */
    int stage6628; /* 0x6628 */
    int next_stage; /* 0x662c */
    int previous_stage; /* 0x6630 */
    int selection_anim; /* 0x6634 */
    int selection; /* 0x6638 */
    int text_progress; /* 0x663c */
    int text_wait; /* 0x6640 */
    int text_limit; /* 0x6644 */
    int text_start; /* 0x6648 */
    int page; /* 0x664c */
    int text_id; /* 0x6650 */
    int send_mode; /* 0x6654 */
    int text_state; /* 0x6658 */
    int item_state; /* 0x665c */
    int item_progress; /* 0x6660 */
    int item_selection; /* 0x6664 */
    int item_wait; /* 0x6668 */
    int item_id; /* 0x666c */
    int item_old; /* 0x6670 */
    int menu_old; /* 0x6674 */
    int general_old; /* 0x6678 */
    int strength; /* 0x667c */
    int scroll; /* 0x6680 */
    int menu_fade; /* 0x6684 */
    int camera_state; /* 0x6688 */
    int camera_time; /* 0x668c */
    int frame_count; /* 0x6690 */
    int general_state; /* 0x6694 */
    unsigned char gap6698[16];
    int leader[2], player, enemy_player, lines[2], menu[6];
    int old_menu[6];            /* 0x66d8 */
    int general_name[12];       /* 0x66f0 */
    int state[54];              /* 0x6720: general and base markers */
    int object_kind[54];        /* 0x67f8 */
    struct { int x, z; } bases[29]; /* 0x68d0 */
    int group_id[24];           /* 0x69b8 */
    int text_handle[8];         /* 0x6a18 */
    int send_x, send_y, send_alpha, send_shade; /* 0x6a38 */
    int fade_active, fade_done, loading_state, loading_time, loading_fade;
    float loading_rate;
    int unknown6a60, bgm_volume, fade_volume;
    int experience, level, next_experience, next_level, general; /* 0x6a6c */
    int hp, attack, defense, soldier; /* 0x6a80 */
    int rank, memory_count, next_hp, next_attack, next_defense; /* 0x6a90 */
    int memory_level, memory_value, unknown6aac;
} BriefingBuf;

extern BriefingBuf *brbuf;
/* VBlank main_callback writes both pad words (0x200c40; installed at 0x201188).
 * Same volatile input contract as 081_title.h and the existing briefing fade loop. */
extern volatile unsigned long pad_data, pad_tr;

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
