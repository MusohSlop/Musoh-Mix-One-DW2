#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: English names in .rodata; Sun Quan reads Sun Jian while the scenario flag is set */
static const char sonkenJr_str[]="Sun Quan";
static const char sonkenPp_str[]="Sun Jian";
typedef struct {char pad[16016];unsigned char leader,scenario;char pad2[6];int side;} MainData;
extern unsigned char scenario_data[8][272];
#else
static char sonkenJr_str[] __attribute__((section(".strings.sonkenJr_str")))="\x91\xb7\x8c\xa0";
static char sonkenPp_str[] __attribute__((section(".strings.sonkenPp_str")))="\x91\xb7\x8c\x98";
typedef struct {char pad[16016];unsigned char leader;char pad2[7];int side;} MainData;
#endif
extern MainData maindata;
extern void g_strcpy2(char*,const char*),g_strncpy2(char*,const char*,int);
extern int KPutsStrLen(const char*),g_strncmp2(const char*,const char*,int);
#if DW2_REGION >= DW2_REGION_US
void g_sonken_strcpy(char *dest,const char *src) {
    int i,length;
    g_strcpy2(dest,src);
    if(maindata.leader==15 && scenario_data[maindata.scenario][maindata.side]==1) {
        length=KPutsStrLen(dest)-2;
        for(i=0;i<length;i++) {
            if(!g_strncmp2(dest+i,sonkenJr_str,8)) {
                g_strncpy2(dest+i,sonkenPp_str,8);i+=7;
            }
        }
    }
}
#else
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
#endif
