extern char *cl2buf;
typedef struct {char pad[15828];int a,b,c;char pad2[36];int current;char tail[152];} MainData;
extern MainData maindata;
extern char *general_name[],*general_char;
extern short cl2_mj_xy[13][6];
extern void g_clear_font_moji(void*,int),KWindowPutType(int),g_strcpy2(char*,const char*),g_strcat2(char*,const char*);
extern int g_set_font_moji3(void*,const char*,const short*,int);
int stgclear2_set_bu_kai(void) {
    int previous=*(int*)(cl2buf+6892);
    int current=maindata.current;
    *(int*)(cl2buf+6892)=current;
    *(int*)(cl2buf+6912)=maindata.c;
    *(int*)(cl2buf+6916)=maindata.a;
    *(int*)(cl2buf+6920)=maindata.b;
    if(previous!=current) {
    g_clear_font_moji(cl2buf+6272,*(int*)(cl2buf+6944));
    if(*(int*)(cl2buf+6892)<46) {
        KWindowPutType(2);
        g_strcpy2(cl2buf+6800,general_name[*(int*)(cl2buf+6892)]);
        g_strcat2(cl2buf+6800,general_char);
        *(int*)(cl2buf+6944)=g_set_font_moji3(cl2buf+6272,cl2buf+6800,cl2_mj_xy[10],0);
        KWindowPutType(0);
    }
    return 1;
    }
    return 0;
}
