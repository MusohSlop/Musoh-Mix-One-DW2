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
typedef struct {char pad[15828];int a,b,c;char pad2[36];int current;char tail[152];} MainData;
extern MainData maindata;
extern char *general_name[],*general_char;
extern short cl2_mj_xy[13][STG_XY_W];
extern void g_clear_font_moji(void*,int),KWindowPutType(int),g_strcpy2(char*,const char*),g_strcat2(char*,const char*);
extern int g_strcmp2(const char*,const char*);
extern int g_set_font_moji3(void*,const char*,const short*,int);
int stgclear2_set_bu_kai(void) {
    int previous=*(int*)(cl2buf+STG_AFTER_TEXT(6892));
    int current=maindata.current;
    *(int*)(cl2buf+STG_AFTER_TEXT(6892))=current;
    *(int*)(cl2buf+STG_AFTER_TEXT(6912))=maindata.c;
    *(int*)(cl2buf+STG_AFTER_TEXT(6916))=maindata.a;
    *(int*)(cl2buf+STG_AFTER_TEXT(6920))=maindata.b;
    if(previous!=current) {
    g_clear_font_moji(cl2buf+STG_AFTER_MODES(6272),*(int*)(cl2buf+STG_AFTER_TEXT(6944)));
    if(*(int*)(cl2buf+STG_AFTER_TEXT(6892))<46) {
#if DW2_REGION == DW2_REGION_DE
        /* Germany: the Obergeneral / Untergeneral ranks get no " " + suffix. */
        g_strcpy2(cl2buf+STG_AFTER_MODES(6800),general_name[*(int*)(cl2buf+STG_AFTER_TEXT(6892))]);
        if(g_strcmp2(general_name[*(int*)(cl2buf+STG_AFTER_TEXT(6892))],"Obergeneral")&&g_strcmp2(general_name[*(int*)(cl2buf+STG_AFTER_TEXT(6892))],"Untergeneral"))
        {
            g_strcat2(cl2buf+STG_AFTER_MODES(6800)," ");
            g_strcat2(cl2buf+STG_AFTER_MODES(6800),general_char);
        }
        *(int*)(cl2buf+STG_AFTER_TEXT(6944))=g_set_font_moji3(cl2buf+STG_AFTER_MODES(6272),cl2buf+STG_AFTER_MODES(6800),cl2_mj_xy[10],0);
#else
        STG_PUT_TYPE(2);
        g_strcpy2(cl2buf+STG_AFTER_MODES(6800),general_name[*(int*)(cl2buf+STG_AFTER_TEXT(6892))]);
#if DW2_REGION >= DW2_REGION_US
        g_strcat2(cl2buf+STG_AFTER_MODES(6800)," ");
#endif
        g_strcat2(cl2buf+STG_AFTER_MODES(6800),general_char);
        *(int*)(cl2buf+STG_AFTER_TEXT(6944))=g_set_font_moji3(cl2buf+STG_AFTER_MODES(6272),cl2buf+STG_AFTER_MODES(6800),cl2_mj_xy[10],0);
        STG_PUT_TYPE(0);
#endif
    }
    return 1;
    }
    return 0;
}
