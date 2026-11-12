static char sonkenJr_str[] __attribute__((section(".strings.sonkenJr_str")))="\x91\xb7\x8c\xa0";
static char sonkenPp_str[] __attribute__((section(".strings.sonkenPp_str")))="\x91\xb7\x8c\x98";
typedef struct {char pad[16016];unsigned char leader;char pad2[7];int side;} MainData;
extern MainData maindata;
extern void g_strcpy2(char*,const char*),g_strncpy2(char*,const char*,int);
extern int KPutsStrLen(const char*),g_strncmp2(const char*,const char*,int);
void g_sonken_strcpy(char *dest,const char *src) {
    int i,length;
    g_strcpy2(dest,src);
    if(maindata.leader==15 && maindata.side==0) {
        length=(KPutsStrLen(dest)-2)*2;
        for(i=0;i<length;i++) {
            if(!g_strncmp2(dest+i,sonkenJr_str,4)) {
                g_strncpy2(dest+i,sonkenPp_str,4);i+=3;
            }
        }
    }
}
