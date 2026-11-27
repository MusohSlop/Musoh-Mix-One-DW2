#include "068_stgclear.h"
/* Europe: the stage-clear work areas (cl1buf, cl2buf, cl3buf) have a 256-byte text buffer
 * (64 in Japan and the US), so every member after it is 192 bytes further on. */
#if DW2_REGION >= DW2_REGION_EU
#define STG_TEXT_N 256
#else
#define STG_TEXT_N 64
#endif
/* Germany: each mode-text buffer is 1728 bytes (1440 elsewhere), so later members move 576 bytes. */
#if DW2_REGION == DW2_REGION_DE
#define STG_MODE_N 1728
#else
#define STG_MODE_N 1440
#endif
#define STG_AFTER_TEXT(o) ((o) + STG_TEXT_N - 64 + 2 * (STG_MODE_N - 1440))
#define STG_AFTER_MODES(o) ((o) + 2 * (STG_MODE_N - 1440))
extern char *cl2buf;
extern unsigned char mem_lev_to[][3];
extern const char *chara_name[],*mem_lev_skill_name[];
extern short cl2_mj_xy[13][STG_XY_W];
extern int stgclear2_set_go_param(int),g_set_font_moji3(void*,const char*,const short*,int);
extern void KWindowPutType(int),g_clear_font_moji(void*,int);
int stgclear2_set_goei(int changed) {
    changed=stgclear2_set_go_param(changed);
    if(changed) {
        STG_PUT_TYPE(2);
        g_clear_font_moji(cl2buf+STG_AFTER_MODES(6272),*(int*)(cl2buf+STG_AFTER_TEXT(6948)));
        *(int*)(cl2buf+STG_AFTER_TEXT(6948))=g_set_font_moji3(cl2buf+STG_AFTER_MODES(6272),chara_name[mem_lev_to[*(int*)(cl2buf+STG_AFTER_TEXT(6896))][0]],cl2_mj_xy[11],0);
        g_clear_font_moji(cl2buf+STG_AFTER_MODES(6272),*(int*)(cl2buf+STG_AFTER_TEXT(6952)));
        *(int*)(cl2buf+STG_AFTER_TEXT(6952))=g_set_font_moji3(cl2buf+STG_AFTER_MODES(6272),mem_lev_skill_name[*(int*)(cl2buf+STG_AFTER_TEXT(6900))],cl2_mj_xy[12],0);
        STG_PUT_TYPE(0);
    }
    return changed;
}
