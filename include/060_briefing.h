#ifndef DW2_060_BRIEFING_REGION_H
#define DW2_060_BRIEFING_REGION_H
#include "region.h"

/* SLUS_200.79 briefing layout. The US build shows three event markers, not four: BriefingBuf
   keeps three event positions, frame rects and event texts, and each frame's packet at 0x21c0 has
   three jr gouraud blocks (0xcc0 bytes, 204 quadwords; JP 0xd10, 209), so everything from 0x3be0 to
   the event block sits 0xa0 lower. The two text buffers that follow are 160 bytes (JP 64), which
   puts 0x6468..0x6698 4 bytes higher; the gap before leader[] is 4 bytes shorter, so 0x66a8 on
   agrees again. Window text rects (bf_j_xy) hold 8 shorts in the US: x y w h col col size pitch,
   KWindowMojiSize takes (size, pitch), and KWindowPutType does not exist.
   Units with their own BriefingBuf view define BRI_LAYOUT_ONLY to take only these macros.
   SLES_500.57: the two text buffers are 256 bytes (US 160), so everything from the US 0x6460 on
   sits 0xc0 higher (BRI_TAIL: leader[] US 0x66a8, EU 0x6768). */
#if DW2_REGION >= DW2_REGION_EU
#define BRI_EVENTS 3
#define BRI_TEXT_LEN 256
#define BRI_XY_W 8
#define BRI_PUT_TYPE(type) ((void)0)
#define BRI_TAIL 0xc0
#define BRI_LOOP_Y 0x1ca /* help line y (PAL screen) */
#elif DW2_REGION >= DW2_REGION_US
#define BRI_EVENTS 3
#define BRI_TEXT_LEN 160
#define BRI_XY_W 8
#define BRI_PUT_TYPE(type) ((void)0)
#define BRI_TAIL 0
#define BRI_LOOP_Y 0x190
#else
#define BRI_EVENTS 4
#define BRI_TEXT_LEN 64
#define BRI_XY_W 6
#define BRI_PUT_TYPE(type) KWindowPutType(type)
#define BRI_TAIL 0
#define BRI_LOOP_Y 0x190
#endif
/* SLES_500.58 / SLES_500.59: the French and German help-line glyph packets at 0x1440 are longer (two frames of
   19 / 17 glyphs, 0x90 bytes each, EU 11), and the German mode-name packets at 0x20 hold 12 glyphs (EU 10), so
   everything from the EU 0x20a0 on sits BRI_BASE (0x900) higher in both. */
#if DW2_REGION == DW2_REGION_FR
#define BRI_MODE_GLYPHS 10
#define BRI_LOOP_GLYPHS 19
#elif DW2_REGION == DW2_REGION_DE
#define BRI_MODE_GLYPHS 12
#define BRI_LOOP_GLYPHS 17
#else
#define BRI_MODE_GLYPHS 10
#define BRI_LOOP_GLYPHS 11
#endif
#define BRI_MODE_SIZE (BRI_MODE_GLYPHS * 0x90)                     /* g_make_mode_moji_vifgt packet per frame */
#define BRI_LOOP_OFS (0x1440 + 2 * (BRI_MODE_SIZE - 0x5a0))        /* help-line packets, BRI_LOOP_SIZE per frame */
#define BRI_LOOP_SIZE (BRI_LOOP_GLYPHS * 0x90)
#define BRI_BASE (BRI_LOOP_OFS + 2 * BRI_LOOP_SIZE - 0x20a0)          /* 0x20a0 and on: 0 here, 0x900 FR/DE */
#define BRI_SHIFT ((4 - BRI_EVENTS) * 0xa0)                         /* 0x3be0..0x6370 sit this much lower */
#define BRI_PACKET_QWC (209 - (4 - BRI_EVENTS) * 5)                 /* quadwords of one frame packet at 0x21c0 */
#define BRI_RECT_OFS (0x63b0 - BRI_SHIFT - (4 - BRI_EVENTS) * 0x10) /* frame_rect (US 0x6300) */
#define BRI_TEXT_OFS (BRI_RECT_OFS + BRI_EVENTS * 8 + 8)              /* first text buffer (US 0x6320) */
#define BRI_MID (BRI_TEXT_OFS + 2 * BRI_TEXT_LEN + BRI_EVENTS * 4 - 0x6468) /* 0x6468..0x6698 move (US +4, EU +0xc4) */
#endif

#ifndef BRI_LAYOUT_ONLY
#ifndef DW2_060_BRIEFING_H
#define DW2_060_BRIEFING_H
/* briefing.c: pre-battle briefing screen. Only the fields used so far are named. */
typedef struct BriefingBuf {
    unsigned char pad0[0x62f0 - BRI_SHIFT + BRI_BASE];
    float camera[4], target[4], saved_camera[4], saved_target[4];
    float from_camera[4], from_target[4], to_camera[4], to_target[4];
    float event_position[BRI_EVENTS][4]; /* 0x6370 (US 0x62d0) */
    short frame_rect[BRI_EVENTS][4];     /* 0x63b0 (US 0x6300) */
    short frame_color[4];       /* 0x63d0 (US 0x6318) */
    unsigned char gap63d8[2 * BRI_TEXT_LEN]; /* two text buffers (US 0x6320) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    int dw2_event_data[BRI_EVENTS]; /* 0x6458 (US 0x6460): (64-bit) the pointers are in dw2_bri_event_data */
#else
    void *event_data[BRI_EVENTS]; /* 0x6458 (US 0x6460) */
#endif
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
    unsigned char gap6698[16 - BRI_MID + BRI_TAIL];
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
#endif /* BRI_LAYOUT_ONLY */
