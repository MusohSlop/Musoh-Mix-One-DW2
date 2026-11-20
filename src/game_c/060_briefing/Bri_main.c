/* briefing.c: menu state machine and loading camera transitions.
 * Camera interpolation expands the exact g_cosPos/g_sinPos siblings. The packet
 * portions still use byte views; their control flow remains nonmatching. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
typedef float f32; typedef double f64;
typedef int s128 __attribute__((mode(TI))); typedef unsigned int u128 __attribute__((mode(TI)));
#define NULL ((void *)0)
#include "ee_macros.h"
#include "060_briefing.h"
#define BRI_FIELD(p,t,o) (*(t)((char *)(p)+(o)))
void Bri_draw();                          /* extern */
s32 Bri_fade_loop();                         /* extern */
void Bri_set();                                  /* extern */
s32 CheckSectorReadList(); /* extern */
void FlushCache();                        /* extern */
void KPutsFade();           /* extern */
void KPutsPlAlphaSet(unsigned int, unsigned int, int);
void KPutsSeatFlagChg();             /* extern */
void KPutsVifTrans();                            /* extern */
s32 NowBgmVolumGet();                        /* extern */
int OMakeMsgVifgt(int, void *, unsigned, int, int, int);
void briefing_se(); /* extern */
s32 check_on_game();                        /* extern */
s32 fade_proc();                         /* extern */
void fade_start();      /* extern */
void g_all_clear_font_moji();              /* extern */
s32 g_get_blink();                      /* extern */
void g_kPutsLoopClear();             /* extern */
void g_set_briefing_stagename();           /* extern */
s32 g_strlen2();                   /* extern */
void get_jh_id();           /* extern */
void kSndWrapBGMvolume(); /* extern */
void kSndWrapFlush();                     /* extern */
void msVoiceOff();                   /* extern */
void msVoiceOn(); /* extern */
void sceVif1PkRef(); /* extern */
s32 set_BriLoopMoji();         /* extern */
void set_briefing_model();                /* extern */
void set_butaijyoho();                        /* extern */
void set_etc_moji();                             /* extern */
s32 set_j_bu();                                  /* extern */
void set_j_gun();                             /* extern */
void set_j_moji();                            /* extern */
void set_j_syo();                             /* extern */
void set_jr_moji();                        /* extern */
void set_menu_VS();                       /* extern */
void set_menu_item_moji();                       /* extern */
void set_menu_moji();                            /* extern */
void set_objalpha();             /* extern */
void set_seigenjikan();                   /* extern */
void set_sh_moji();                              /* extern */
int wait_vsync(void);                               /* extern */
extern int OFontSize[3];
extern float bf_sh_cam[][4];

extern s32 counter_345;
extern unsigned char gVif1Packet[2][32];
extern u64 (*gulClutData)[4];
extern unsigned char maindata[];
static const char loading_text[] __attribute__((section(".rodata.loading"))) = "NOW LOADING";

static __inline__ float cos_position(float start, float end, float rate)
{
    if (rate > 1.0f) rate = 1.0f;
    if (rate < 0.0f) rate = 0.0f;
    return start + (end - start) * (1.0f - ee_vu0_cos(rate * 3.1415927f)) * 0.5f;
}
static __inline__ float sin_position(float start, float end, float rate)
{
    if (rate > 1.0f) rate = 1.0f;
    if (rate < 0.0f) rate = 0.0f;
    return start + (end - start) * ee_vu0_sin(rate * 1.5707964f);
}
static __inline__ float line_position(float start, float end, float rate)
{
    if (rate > 1.0f) rate = 1.0f;
    if (rate < 0.0f) rate = 0.0f;
    return start + (end - start) * rate;
}

static __inline__ int general_marker(int side, int general)
{
    int index, count = side == 0 ? 0 : 12;
    for (index = 0; index < 12; index++) {
        if (check_on_game(side, index) >= 5) {
            if (index == general) break;
            count++;
        }
    }
    return count;
}

static __inline__ void make_loading_glyphs(u64 *packet, int font, int x, int y,
                                           const char *text, int count, u64 palette)
{
    int i, length;
    char ch;
    length = g_strlen2(text);
    for (i = 0; i < count; i++) {
        if (i < length) ch = *text++;
        else ch = 32;
        FlushCache(0);
        OMakeMsgVifgt((unsigned char)ch, packet, OFontSize[font], font, x, y);
        packet[5] = 860;
        packet[4] = (packet[4] & 0xfff8001fffffffffULL) |
                    ((gulClutData[(int)palette][0] >> 6) << 37);
        x += OFontSize[font];
        packet += 18;
    }
}

s32 Bri_main(void) {
    s32 result;
    s32 loop_text;
    s32 next_frame;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f3_4;
    void *var_a1;
    void *var_a1_2;
    void *var_v1;
    void *var_v1_2;
    s32 temp_a0_2;
    s32 temp_a0_9;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_6;
    s32 temp_a1_7;
    s32 temp_a1_8;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    u64 temp_a4_5;
    s32 temp_hi;
    s32 temp_hi_2;
    s32 temp_lo;
    s32 temp_s1;
    s32 temp_s2_3;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0;
    s32 text_length;
    s32 i;
    s32 general_count;
    s32 packet_offset;
    s32 text_x;
    s32 repeat_wait;
    s32 character_index;
    s32 menu_changed;
    s32 side;
    s32 update_text;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_4;
    s64 temp_a0_5;
    s64 temp_a0_6;
    s64 temp_a0_7;
    s64 temp_a0_8;
    s64 temp_a1_3;
    s64 temp_a1_4;
    s64 temp_a3;
    s64 temp_a3_2;
    s64 temp_s2_4;
    s64 temp_v0_7;
    s64 temp_v1_10;
    const char *text;
    const char *var_v1_4;
    s8 character;
    u32 temp_a0_3;
    u32 temp_a0_4;
    u32 temp_v1_2;
    u32 temp_v1_4;
    u32 var_v0_7;
    u32 var_v1_3;
    void *temp_a1_5;
    void *temp_a2_4;
    void *temp_a4;
    void *temp_a4_2;
    void *temp_a4_3;
    void *temp_a4_4;
    BriefingBuf *temp_a5;
    void *temp_a6;
    void *temp_s0;
    BriefingBuf *copy_buffer;
    BriefingBuf *load_buffer;
    BriefingBuf *temp_v1_6;
    BriefingBuf *temp_v1_7;
    void *font;
    void *glyph_packet;
    void *var_v0_10;
    void *var_v0_3;
    void *var_v0_5;
    void *var_v0_6;
    void *var_v0_8;
    void *var_v0_9;
    void *var_v1_5;

    menu_changed = 0;
    temp_a1 = brbuf->stage6628;
    brbuf->send_mode = 0;
    update_text = 0;
    repeat_wait = 0;
    brbuf->text_limit = 0xA;
    brbuf->next_stage = temp_a1;
    brbuf->item_selection = 4;
    brbuf->menu_old = -1;
    brbuf->item_old = -1;
    brbuf->previous_stage = temp_a1;
    brbuf->item_id = -1;
    brbuf->general_old = -1;
    loop_text = set_BriLoopMoji();
    temp_v0 = Bri_fade_loop(0);
    result = temp_v0;
    if (temp_v0 == 0) {
        do {
            if (update_text == 1) {
                update_text = 0;
                loop_text = set_BriLoopMoji();
            }
            if (menu_changed == 1) {
                set_menu_moji();
                brbuf->text_limit = 0xA;
                brbuf->item_selection = 4;
                set_objalpha(0);
                var_v0 = 0;
                temp_v1 = brbuf->stage6628;
                if (temp_v1 > 0) {
                    var_v0 = ((brbuf->mode6618 ^ 1) != 0) ? 0 : menu_changed;
                }
                temp_v1_2 = temp_v1 + var_v0;
                if (temp_v1_2 < 7U) {
                    switch (temp_v1_2) {            /* switch 1 */
                    case 0:                         /* switch 1 */
                        set_menu_VS(0);
                        set_menu_VS(1);
                        break;
                    case 1:                         /* switch 1 */
                        brbuf->text_wait = 0;
                        brbuf->text_state = 0;
                        brbuf->text_limit = 0;
                        brbuf->send_mode = 0;
                        brbuf->text_id = -1;
                        brbuf->text_progress = 0;
                        brbuf->text_start = 0;
                        msVoiceOn(1, 0, 0, 0x7F, 0x40);
                        break;
                    case 2:                         /* switch 1 */
                        brbuf->item_wait = 0;
                        brbuf->item_selection = 0;
                        brbuf->item_progress = 0;
                        brbuf->item_state = 0;
                        brbuf->camera_state = 0U;
                        set_objalpha(2);
                        set_seigenjikan(1);
                        break;
                    case 3:                         /* switch 1 */
                        set_j_moji();
                        set_j_gun(0);
                        set_j_syo(0);
                        var_a0 = 0;
                        goto block_16;
                    case 4:                         /* switch 1 */
                        set_j_moji();
                        set_j_gun(1);
                        set_j_syo(1);
                        var_a0 = 1;
block_16:
                        brbuf->strength = set_j_bu(var_a0);
                        brbuf->camera_state = 0U;
                        break;
                    case 5:                         /* switch 1 */
                        set_butaijyoho();
                        brbuf->camera_state = 0U;
                        break;
                    case 6:                         /* switch 1 */
                        brbuf->general_state = 0;
                        break;
                    }
                }
                menu_changed = 0;
            } else if (brbuf->menu_fade != 0) {
                set_menu_moji();
            }
            Bri_set();
            set_briefing_model(1);
            set_etc_moji();
            set_sh_moji();
            temp_v1_3 = brbuf->stage6628;
            var_v0_2 = 0;
            if (temp_v1_3 > 0) {
                var_v0_2 = brbuf->mode6618 == 1;
            }
            temp_v1_4 = temp_v1_3 + var_v0_2;
            switch (temp_v1_4) {                    /* switch 2 */
            case 0:                                 /* switch 2 */
                if (repeat_wait == 0) {
                    if (pad_data & 0x10) {
                        repeat_wait = 0xA;
                        temp_a2 = brbuf->menu_count;
                        brbuf->menu[0] = (s32) ((s32) ((brbuf->menu[0] + temp_a2) - 1) % temp_a2);
                        briefing_se(1, 0x70);
                    } else if (pad_data & 0x40) {
                        temp_hi = (s32) (brbuf->menu[0] + 1) % (s32) brbuf->menu_count;
                        brbuf->menu[0] = temp_hi;
                        repeat_wait = 0xA;
                        briefing_se(1, 0x70);
                    } else if (pad_tr & 8) {
                        temp_v0_2 = brbuf->menu_count - 1;
                        if (brbuf->menu[0] == temp_v0_2) {
                            repeat_wait = 0xA;
                            result = 1;
                            brbuf->menu_fade = 0xA;
                            briefing_se(3, 0x70);
                        } else {
                            brbuf->menu[0] = temp_v0_2;
                            repeat_wait = 0xA;
                            briefing_se(1, 0x70);
                        }
                    } else if ((pad_tr & 0x4000) && (brbuf->mode6618 == 1)) {
                        repeat_wait = 0xA;
                        result = 1;
                        brbuf->menu_fade = 0xA;
                        briefing_se(4, 0x70);
                    }
                }
                if (pad_tr & 0x2000) {
                    if (result == 0) {
                        temp_a0_2 = brbuf->menu[0];
                        if (temp_a0_2 < (brbuf->menu_count - 1)) {
                            brbuf->next_stage = (s32) (temp_a0_2 + 1);
                        } else {
                            result = 1;
                        }
                        if (result != 1) {
                            temp_v1_5 = brbuf->next_stage;
                            if (temp_v1_5 == 2) {
                                general_count = general_marker(0, 12);
                                if (general_count != 0) {
                                    goto block_68;
                                }
                                goto block_67;
                            }
                            if (temp_v1_5 == 3) {
                                general_count = general_marker(1, 12);
                                if ((general_count ^ 0xC) == 0) {
block_67:
                                    brbuf->next_stage = (s32) brbuf->stage6628;
                                default:            /* switch 2 */
                                } else {
                                    goto block_68;
                                }
                            } else {
block_68:
                                set_menu_VS(0);
                                goto block_69;
                            }
                        } else {
block_69:
                            repeat_wait = 0xA;
                            brbuf->menu_fade = 0xA;
                            briefing_se(3, 0x70);
                            goto block_70;
                        }
                    } else {
                        goto block_71;
                    }
                } else {
block_70:
block_71:
                    if (repeat_wait == 0xA) {
                        menu_changed = 1;
                        update_text = 1;
                    }
                }
                break;
            case 1:                                 /* switch 2 */
                if (pad_tr & 0x2000) {
                    msVoiceOff(1, brbuf->text_state);
                    if (brbuf->text_start == 0) {
                        g_all_clear_font_moji((char *)brbuf + 0x3EC0);
                        set_menu_item_moji();
                        if (brbuf->text_limit < 0xA) {
                            brbuf->text_limit = -1;
                        } else {
                            temp_a2_2 = brbuf->text_state + 1;
                            brbuf->text_state = temp_a2_2;
                            msVoiceOn(1, 0, temp_a2_2, 0x7F, 0x40);
                            brbuf->text_limit = 0;
                        }
                        brbuf->text_wait = 0;
                        briefing_se(3, 0x70);
                        goto block_79;
                    }
                    goto block_82;
                }
block_79:
                if (pad_tr & 0x4000) {
                    msVoiceOff(1, brbuf->text_state);
                }
block_81:
                if (pad_tr & 0x4000) {
block_82:
                    briefing_se(4, 0x70);
block_83:
                    update_text = 1;
                    set_menu_VS(0);
                    menu_changed = 1;
                    g_all_clear_font_moji((char *)brbuf + 0x3EC0);
                    g_set_briefing_stagename((char *)brbuf + 0x3EC0);
                    brbuf->next_stage = 0;
                    brbuf->menu_fade = -0xA;
                }
                break;
            case 2:                                 /* switch 2 */
                temp_a0_3 = brbuf->camera_state;
                temp_v1_6 = brbuf;
                switch (temp_a0_3) {                /* switch 3 */
                case 0:                             /* switch 3 */
                    copy_buffer = brbuf;
                    EE_COPY16(copy_buffer->saved_camera, copy_buffer->camera);
                    var_a1 = (char *)copy_buffer + 0x6320;
                    var_v1 = (char *)copy_buffer + 0x6300;
                    goto block_111;
                case 1:                             /* switch 3 */ {
                    BriefingBuf *buffer = brbuf;
                    EE_COPY16(buffer->from_camera, buffer->camera);
                    EE_COPY16(buffer->from_target, buffer->target);
                    buffer->to_camera[0] = bf_sh_cam[maindata[0x3e91]][0];
                    buffer->to_camera[1] = bf_sh_cam[maindata[0x3e91]][1];
                    buffer->to_camera[2] = bf_sh_cam[maindata[0x3e91]][2];
                    EE_COPY16(buffer->to_target, buffer->target);
                    buffer->to_target[1] = bf_sh_cam[maindata[0x3e91]][3];
                    buffer->camera_state = (u32) (buffer->camera_state + 1);
                    break;
                }
                case 2:                             /* switch 3 */
                case 6:                             /* switch 3 */ {
                    BriefingBuf *buffer = brbuf;
                    EE_COPY16(buffer->from_camera, buffer->camera);
                    EE_COPY16(buffer->from_target, buffer->target);
                    buffer->camera_time = 0;
                    buffer->camera_state = (u32) (buffer->camera_state + 1);
                    break;
                }
                case 3:                             /* switch 3 */
                case 7:                             /* switch 3 */
                    temp_f20 = (f32) temp_v1_6->camera_time / 10.0f;
                    {
                        f32 *cam = temp_v1_6->target;
                        for (i=0; i<3; i++) {
                            cam[-4] = cos_position(cam[12], cam[20], temp_f20);
                            cam[0] = cos_position(cam[16], cam[24], temp_f20);
                            cam++;
                        }
                    }
                    temp_v0_3 = brbuf->camera_time + 1;
                    brbuf->camera_time = temp_v0_3;
                    if (temp_v0_3 >= 0xB) {
                        copy_buffer = brbuf;
                        goto block_112;
                    }
                    break;
                case 4:                             /* switch 3 */
                    if (pad_tr & 0x4000) {
                        briefing_se(4, 0x70);
                        brbuf->camera_state = (u32) (brbuf->camera_state + 1);
                    } else if (pad_tr & 0x2000) {
                        if (brbuf->item_wait == 0) {
                            if (brbuf->item_selection < 4) {
                                g_all_clear_font_moji((char *)brbuf + 0x3EC0);
                                set_menu_item_moji();
                                set_seigenjikan(1);
                                brbuf->item_id = -1;
                                brbuf->item_progress = 0;
                                brbuf->item_old = -1;
                                brbuf->item_selection = -1;
                            }
                            briefing_se(3, 0x70);
                        }
                    }
                    break;
                case 5:                             /* switch 3 */
                    copy_buffer = brbuf;
                    EE_COPY16(copy_buffer->to_camera, copy_buffer->saved_camera);
                    var_a1 = (char *)copy_buffer + 0x6360;
                    goto block_110;
                case 8:                             /* switch 3 */
                    copy_buffer = brbuf;
                    EE_COPY16(copy_buffer->camera, copy_buffer->saved_camera);
                    var_a1 = (char *)copy_buffer + 0x6300;
block_110:
                    var_v1 = (char *)copy_buffer + 0x6320;
block_111:
                    EE_COPY16(var_a1, var_v1);
block_112:
                    copy_buffer->camera_state = (s32) (copy_buffer->camera_state + 1);
                    break;
                }
                var_v0_4 = brbuf->camera_state < 9;
                goto block_178;
            case 3:                                 /* switch 2 */
                side = 0;
                goto block_117;
            case 4:                                 /* switch 2 */
                side = 1;
block_117:
                temp_a0_4 = brbuf->camera_state;
                temp_v1_7 = brbuf;
                switch (temp_a0_4) {                /* switch 4 */
                case 0:                             /* switch 4 */
                    copy_buffer = brbuf;
                    EE_COPY16(copy_buffer->saved_camera, copy_buffer->camera);
                    var_a1_2 = (char *)copy_buffer + 0x6320;
                    var_v1_2 = (char *)copy_buffer + 0x6300;
                    goto block_164;
                case 1:                             /* switch 4 */
                    if (side >= 0) {
                        general_count = general_marker(side, temp_v1_7->leader[side]);
                    } else {
                        general_count = general_marker(0, brbuf->player);
                    }
                    brbuf->to_camera[0] = 420.0f;
                    brbuf->to_camera[1] = 220.0f;
                    brbuf->to_camera[2] = (f32) brbuf->camera[2];
                    EE_COPY16(brbuf->to_target, (char *)(((general_count * 0x10) + (char *)brbuf)) + 0x5210);
                    brbuf->camera_state = (u32) (brbuf->camera_state + 1);
                    brbuf->to_target[1] = (f32) (brbuf->to_target[1] + -50.0f);
                    break;
                case 2:                             /* switch 4 */
                case 6:                             /* switch 4 */
                    EE_COPY16(temp_v1_7->from_camera, temp_v1_7->camera);
                    EE_COPY16(temp_v1_7->from_target, temp_v1_7->target);
                    temp_v1_7->camera_time = 0;
                    temp_v1_7->camera_state = (u32) (temp_v1_7->camera_state + 1);
                    /* fallthrough */
                case 3:                             /* switch 4 */
                case 7:                             /* switch 4 */
                    temp_f20 = (f32) temp_v1_7->camera_time / 10.0f;
                    for (i=0; i<3; i++) {
                        temp_v1_7->camera[i] = cos_position(temp_v1_7->from_camera[i], temp_v1_7->to_camera[i], temp_f20);
                        temp_v1_7->target[i] = cos_position(temp_v1_7->from_target[i], temp_v1_7->to_target[i], temp_f20);
                    }
                    temp_v0_4 = brbuf->camera_time + 1;
                    brbuf->camera_time = temp_v0_4;
                    if (temp_v0_4 >= 0xB) {
                        copy_buffer = brbuf;
                        goto block_165;
                    }
                    break;
                case 4:                             /* switch 4 */
                    if (pad_tr & 0x4000) {
                        briefing_se(4, 0x70);
                        brbuf->camera_state = (u32) (brbuf->camera_state + 1);
                    } else if (side >= 0) {
                        if (pad_data & 0x80) {
                            brbuf->selection = 1;
                            brbuf->selection_anim = 0xA;
                            get_jh_id(side, -1);
                        } else if (pad_data & 0x20) {
                            brbuf->selection = 2;
                            brbuf->selection_anim = 0xA;
                            get_jh_id(side, 1);
                        }
                        if (brbuf->selection_anim == 0xA) {
                            g_all_clear_font_moji((char *)brbuf + 0x3EC0);
                            set_menu_item_moji();
                            set_j_moji();
                            set_j_gun(side);
                            set_j_syo(side);
                            brbuf->strength = set_j_bu(side);
                            briefing_se(1, 0x70);
                            brbuf->camera_state = 1U;
                        }
                    }
                    break;
                case 5:                             /* switch 4 */
                    copy_buffer = brbuf;
                    EE_COPY16(copy_buffer->to_camera, copy_buffer->saved_camera);
                    var_a1_2 = (char *)copy_buffer + 0x6360;
                    goto block_163;
                case 8:                             /* switch 4 */
                    copy_buffer = brbuf;
                    EE_COPY16(copy_buffer->camera, copy_buffer->saved_camera);
                    var_a1_2 = (char *)copy_buffer + 0x6300;
block_163:
                    var_v1_2 = (char *)copy_buffer + 0x6320;
block_164:
                    EE_COPY16(var_a1_2, var_v1_2);
block_165:
                    copy_buffer->camera_state = (s32) (copy_buffer->camera_state + 1);
                    break;
                }
                { s32 flag = brbuf->camera_state < 9; var_v0_4 = flag; }
                goto block_178;
            case 5:                                 /* switch 2 */
                if (check_on_game(0, brbuf->player) >= 5) {
                    side = -1;
                    goto block_117;
                }
                goto block_81;
            case 6:                                 /* switch 2 */
                temp_v1_8 = brbuf->general_state;
                switch (temp_v1_8) {                /* switch 5; irregular */
                case 0:                             /* switch 5 */
                    set_jr_moji();
                    goto block_176;
                case 1:                             /* switch 5 */
                    if (pad_tr & 0x4000) {
                        g_all_clear_font_moji((char *)brbuf + 0x3EC0);
                        set_menu_item_moji();
                        briefing_se(4, 0x70);
block_176:
                        brbuf->general_state = (s32) (brbuf->general_state + 1);
                    }
                    break;
                }
                { s32 flag = brbuf->general_state < 2; var_v0_4 = flag; }
block_178:
                if (var_v0_4 == 0) {
                    goto block_83;
                }
                break;
            }
            if (repeat_wait != 0) repeat_wait--;
            if (brbuf->selection_anim == 0 || --brbuf->selection_anim == 0) {
                brbuf->selection = 0;
            }
            if (menu_changed == 1) {
                brbuf->stage6628 = (s32) brbuf->next_stage;
            }
            if (pad_data & 8) {
                result = (pad_data & 1) ? 3 : result;
            }
            Bri_draw(1);
            KPutsVifTrans();
            kSndWrapFlush(1);
            wait_vsync();
            brbuf->time = (s32) (brbuf->time + 1);
        } while (result == 0);
    }
    if (brbuf->mode6618 == 0) {
        temp_a5 = brbuf;
        temp_a5->fade_active = 0;
        temp_v1_9 = ((result ^ 1) == 0) ? 0 : result;
        temp_a5->loading_state = 0U;
        result = temp_v1_9;
        temp_a5->loading_rate = 0.0f;
        if (temp_v1_9 == 0) {
loop_191:
            switch (temp_a5->loading_state) {                     /* switch 6 */
            case 0:                                 /* switch 6 */
                KPutsFade(loop_text, 1, 0x1D);
                load_buffer = brbuf;
                EE_COPY16(load_buffer->from_camera, load_buffer->camera);
                EE_COPY16(load_buffer->from_target, load_buffer->target);
                general_count = 0;
                temp_s2_3 = load_buffer->player;
                load_buffer->to_camera[0] = 0;
                i = 0;
                load_buffer->to_camera[1] = 0;
                load_buffer->to_camera[2] = (f32) load_buffer->camera[2];
                general_count = general_marker(0, temp_s2_3);
                EE_COPY16(brbuf->to_target, (char *)(((general_count * 0x10) + (char *)brbuf)) + 0x5210);
                brbuf->loading_state = (u32) (brbuf->loading_state + 1);
                brbuf->loading_time = 0;
            default:                                /* switch 6 */
                break;
            case 1:                                 /* switch 6 */
                temp_a6 = (char *)temp_a5 + ((*(s32 *)0x70003FFC * 0xD10) + 0x21C0);
                temp_a1_2 = temp_a5->loading_time;
                if (temp_a1_2 < 0x1E) {
                    side = 0x80 - ((s32) (temp_a1_2 << 7) / 30);
                } else {
                    side = 0;
                }
                temp_a1_3 = (u64)side << 0x18;
                temp_a4 = temp_a6 + 0x930;
                temp_a0_5 = temp_a1_3 | (((s64)0x8010 << 0x11));
                temp_v0_7 = temp_a1_3 | ((((1ULL << 0x10) | 0x60) << 0x10) | 0x6060);
                BRI_FIELD(temp_a6, s64 *, 0x30) = temp_v0_7;
                BRI_FIELD(temp_a6, s64 *, 0x70) = temp_v0_7;
                BRI_FIELD(temp_a6, s64 *, 0xB0) = temp_v0_7;
                BRI_FIELD(temp_a4, s64 *, 0x38) = temp_a0_5;
                BRI_FIELD(temp_a4, s64 *, 0x18) = temp_v0_7;
                temp_v1_10 = ((u64)(side >> 1) << 0x18) | ((((1ULL << 0x10) | 0x50) << 0x10) | 0x5050);
                BRI_FIELD(temp_a4, s64 *, 8) = temp_v0_7;
                font = (char *)temp_a5 + 0x3EC0;
                BRI_FIELD(temp_a4, s64 *, 0x28) = temp_a0_5;
                temp_a4 = temp_a6 + 0x980;
                temp_a0_6 = (*(s64 *)((char *)temp_a4 - 0x48));
                temp_a3 = (*(s64 *)((char *)temp_a4 - 0x28));
                BRI_FIELD(temp_a4, s64 *, 0x38) = temp_a0_6;
                BRI_FIELD(temp_a4, s64 *, 0x28) = temp_a0_6;
                BRI_FIELD(temp_a4, s64 *, 0x18) = temp_a3;
                BRI_FIELD(temp_a4, s64 *, 8) = temp_a3;
                temp_a4 = temp_a6 + 0x890;
                BRI_FIELD(temp_a4, s64 *, 0x38) = temp_v1_10;
                BRI_FIELD(temp_a4, s64 *, 8) = temp_v1_10;
                BRI_FIELD(temp_a4, s64 *, 0x18) = temp_v1_10;
                BRI_FIELD(temp_a4, s64 *, 0x28) = (s64) (temp_a1_3 | ((((1ULL << 0x10) | 0xB0) << 0x10) | 0x8080));
                temp_a4 = temp_a6 + 0x8E0;
                temp_a0_7 = (*(s64 *)((char *)temp_a4 - 0x48));
                BRI_FIELD(temp_a4, s64 *, 0x38) = temp_a0_7;
                BRI_FIELD(temp_a4, s64 *, 0x18) = (s64) (*(s64 *)((char *)temp_a4 - 0x38));
                BRI_FIELD(temp_a4, s64 *, 0x28) = (s64) (*(s64 *)((char *)temp_a4 - 0x28));
                BRI_FIELD(temp_a4, s64 *, 8) = temp_a0_7;
                {
                    typedef struct BriFontRows {
                        int handles[50];
                        int used[50];
                    } BriFontRows;
                    const BriFontRows *fonts = font;
                    for (i = 0; i < 50; i++) {
                        if (fonts->used[i] > 0)
                            KPutsPlAlphaSet(fonts->handles[i], 1, side);
                    }
                }
                var_v0_6 = (*(s32 *)0x70003FFC * 0x5A0) + ((char *)brbuf + 0x20);
                temp_a1_4 = ((u64)side << 0x18) | ((((1ULL << 0x10) | 0x80) << 0x10) | 0x8080);
                i = 9;
                do {
                    BRI_FIELD(var_v0_6, s64 *, 0x10) = temp_a1_4;
                    i -= 1;
                    BRI_FIELD(var_v0_6, s64 *, 0x28) = temp_a1_4;
                    BRI_FIELD(var_v0_6, s64 *, 0x40) = temp_a1_4;
                    BRI_FIELD(var_v0_6, s64 *, 0x58) = temp_a1_4;
                    var_v0_6 += 0x90;
                } while (i >= 0);
                if (brbuf->loading_time >= 0x1F) {
                    g_kPutsLoopClear();
                    temp_v1_6 = brbuf;
                    var_v0_7 = temp_v1_6->loading_state;
                    goto block_223;
                }
                break;
            case 2:                                 /* switch 6 */
                side = 0;
                do {
                    text_length = 0;
                    var_v1_4 = loading_text;
                    temp_a2_3 = side + 1;
                    temp_a1_5 = (side * 0x630) + (char *)temp_a5 + 0x1440;
                    next_frame = temp_a2_3;
                    if (*loading_text != 0) {
                        do {
                            text_length += 1;
                            var_v1_4 += 1;
                        } while (*var_v1_4 != 0);
                    }
                    make_loading_glyphs((u64 *)temp_a1_5, 1,
                                        0x270 - text_length * 0x14, 0x190,
                                        loading_text, 11, 81);
                    i = 0xA;
                    temp_a3_2 = (((1ULL << 0x10) | 0x80) << 0x10) | 0x8080;
                    temp_a5 = brbuf;
                    temp_a2_4 = (char *)temp_a5 + 0x1460;
                    var_v0_8 = (side * 0x630) + (char *)temp_a2_4;
loop_220:
                    BRI_FIELD(var_v0_8, s64 *, 0x10) = temp_a3_2;
                    i -= 1;
                    BRI_FIELD(var_v0_8, s64 *, 0x28) = temp_a3_2;
                    BRI_FIELD(var_v0_8, s64 *, 0x40) = temp_a3_2;
                    BRI_FIELD(var_v0_8, s64 *, 0x58) = temp_a3_2;
                    var_v0_8 += 0x90;
                    if (i >= 0) {
                        goto loop_220;
                    }
                    side = next_frame;
                } while (side < 2);
                temp_v1_6 = brbuf;
                var_v0_7 = temp_v1_6->loading_state;
                temp_v1_6->loading_time = 0;
block_223:
                temp_v1_6->loading_state = (s32) (var_v0_7 + 1);
                break;
            case 3:                                 /* switch 6 */
                temp_a1_6 = temp_a5->loading_time;
                temp_a2 = 128;
                temp_hi_2 = temp_a1_6 % temp_a2;
                temp_a1_7 = (temp_a1_6 / temp_a2) & 1;
                temp_a4_5 = (((1ULL << 0x10) | 0x80) << 0x10) | 0x8080;
                temp_a2_4 = (char *)temp_a5 + 0x1460;
                temp_a0_8 = ((s64) ((temp_a1_7 != 0) ? (temp_a2 - temp_hi_2) : temp_hi_2) << 0x18) | temp_a4_5;
                i = 0xA;
                var_v1_5 = (*(s32 *)0x70003FFC * 0x630) + temp_a2_4;
                do {
                    BRI_FIELD(var_v1_5, s64 *, 0x10) = temp_a0_8;
                    i -= 1;
                    BRI_FIELD(var_v1_5, s64 *, 0x28) = temp_a0_8;
                    BRI_FIELD(var_v1_5, s64 *, 0x40) = temp_a0_8;
                    BRI_FIELD(var_v1_5, s64 *, 0x58) = temp_a0_8;
                    var_v1_5 += 0x90;
                } while (i >= 0);
                temp_f20 = (f32) temp_a5->loading_time / 1200.0f;
                if (temp_f20 > 0.8f) {
                    temp_f20 = 0.8f;
                }
                {
                    f32 *cam = temp_a5->target;
                    for (i=0; i<3; i++) {
                        cam[-4] = line_position(cam[12], cam[20], temp_f20);
                        cam[0] = sin_position(cam[16], cam[24], temp_f20 * 1.5f);
                        cam++;
                    }
                }
                if (CheckSectorReadList() != 0) {
                    fade_start(0x3C, 0, 1);
                    brbuf->fade_active = 1;
                    brbuf->loading_state = (u32) (brbuf->loading_state + 1);
                    brbuf->loading_rate = temp_f20;
                    brbuf->loading_fade = 0;
                    brbuf->bgm_volume = NowBgmVolumGet();
                }
                break;
            case 4:                                 /* switch 6 */
                temp_v0_8 = temp_a5->loading_fade;
                temp_f3_4 = temp_a5->loading_rate;
                temp_f20 = temp_f3_4 + (((0.95f - temp_f3_4) * (f32) temp_v0_8) / 60.0f);
                if (temp_f20 > 0.95f) {
                    temp_f20 = 0.95f;
                }
                temp_a5->loading_fade = (s32) (temp_v0_8 + 1);
                i = 2;
                {
                    f32 *cam = temp_a5->target;
                    for (i=0; i<3; i++) {
                        cam[-4] = line_position(cam[12], cam[20], temp_f20);
                        cam[0] = sin_position(cam[16], cam[24], temp_f20 * 1.5f);
                        cam++;
                    }
                }
                temp_f2 = (f32) brbuf->loading_fade;
                brbuf->camera[2] = (f32) (brbuf->camera[2] + (temp_f2 * 0.0005454154f * temp_f2));
                break;
            }
            temp_s2_4 = ((s64)0xC000 << 0x11);
            brbuf->loading_time = (s32) (brbuf->loading_time + 1);
            set_briefing_model(1);
            temp_s0 = (*(s32 *)0x70003FFC * 0x70) + (char *)brbuf + 0x3C00;
            temp_s1 = (s32) counter_345 >> 3;
            BRI_FIELD(temp_s0, s64 *, 8) = (s64) (((u64)(g_get_blink(temp_s1, 0x40) + 0x10) << 0x10) | temp_s2_4);
            BRI_FIELD(temp_s0, s64 *, 0x18) = (s64) (((u64)(g_get_blink(temp_s1 + 0x20, 0x40) + 0x10) << 0x10) | temp_s2_4);
            BRI_FIELD(temp_s0, s64 *, 0x28) = (s64) (((u64)(g_get_blink(temp_s1 + 0x40, 0x40) + 0x10) << 0x10) | temp_s2_4);
            BRI_FIELD(temp_s0, s64 *, 0x38) = (s64) (((u64)(g_get_blink(temp_s1 + 0x60, 0x40) + 0x10) << 0x10) | temp_s2_4);
            counter_345 += 1;
            Bri_draw(1);
            if (brbuf->loading_state == 3) {
                i = 0xA;
                packet_offset = 0;
                do {
                    i -= 1;
                    temp_a0_9 = *(s32 *)0x70003FFC;
                    sceVif1PkRef(gVif1Packet[temp_a0_9], (char *)brbuf + (temp_a0_9 * 0x630 + 0x1440) + packet_offset, 9, 0, 0, 0);
                    packet_offset += 0x90;
                } while (i >= 0);
            }
            KPutsVifTrans();
            kSndWrapFlush(1);
            if (brbuf->fade_active != 1) {
                brbuf->fade_done = 0;
            } else {
                temp_a1_8 = *(s32 *)0x70003FFC;
                brbuf->fade_done = fade_proc(gVif1Packet[temp_a1_8], temp_a1_8);
                temp_lo = (s32) (brbuf->bgm_volume * (0x3C - brbuf->loading_fade)) / 60;
                brbuf->fade_volume = temp_lo;
                if (temp_lo > 0x1FFF) {
                    brbuf->fade_volume = 0x1FFF;
                }
                if (brbuf->fade_volume < 0) {
                    brbuf->fade_volume = 0;
                }
                kSndWrapBGMvolume(brbuf->fade_volume);
            }
            wait_vsync();
            if (!(pad_data & 8) || ((s32) (pad_data & 1) == 0)) {
                if (brbuf->fade_done != 1) {
                    brbuf->time = (s32) (brbuf->time + 1);
                    if (result == 0) {
                        temp_a5 = brbuf;
                        goto loop_191;
                    }
                } else {
                    result = 1;
                }
            } else {
                result = 3;
            }
        }
    } else {
        result = ((Bri_fade_loop(1) ^ 3) == 0) ? 3 : result;
        g_kPutsLoopClear();
        if (brbuf->mode6618 == 1) {
            KPutsSeatFlagChg(loop_text >> 0x10, 0);
        }
        g_all_clear_font_moji((char *)brbuf + 0x3EC0);
    }
    wait_vsync();
    wait_vsync();
    return result;
}
