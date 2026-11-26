#include "068_stgclear.h"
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
        g_clear_font_moji(cl2buf+6272,*(int*)(cl2buf+6948));
        *(int*)(cl2buf+6948)=g_set_font_moji3(cl2buf+6272,chara_name[mem_lev_to[*(int*)(cl2buf+6896)][0]],cl2_mj_xy[11],0);
        g_clear_font_moji(cl2buf+6272,*(int*)(cl2buf+6952));
        *(int*)(cl2buf+6952)=g_set_font_moji3(cl2buf+6272,mem_lev_skill_name[*(int*)(cl2buf+6900)],cl2_mj_xy[12],0);
        STG_PUT_TYPE(0);
    }
    return changed;
}
