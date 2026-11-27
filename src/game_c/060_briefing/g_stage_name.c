#include "region.h"
typedef unsigned char u8;
typedef struct { u8 pad[16016];u8 leader,stage,pad2[6];int mode;u8 tail[4]; } MainData;
extern MainData maindata;
extern char *bf_guntai[8][2],*bf_guntaiC[8][2];
#if DW2_REGION == DW2_REGION_FR
static const char sonken_name[]="Troupes de Sun Jian";
static const char sonken_nameC[]="Troupes de Sun Jian\x1b" "F3";
#elif DW2_REGION == DW2_REGION_DE
static const char sonken_name[]="Armee von Sun Jian";
static const char sonken_nameC[]="Armee von Sun Jian\x1b" "F3";
#elif DW2_REGION >= DW2_REGION_US
static const char sonken_name[]="Sun Jian's Forces";
static const char sonken_nameC[]="Sun Jian's \x1b" "F3Forces";
#endif
char *g_stage_name(int side,int stage,int leader,int colored) {
    char *name;
    if(stage<0) stage=maindata.stage;
    if(leader<0) leader=maindata.leader;
    if(maindata.mode==1) side^=1;
    if(colored==1)name=bf_guntaiC[stage][side];
    else name=bf_guntai[stage][side];
    if(maindata.mode==0 && stage<7 && stage>=4 && side==0 && leader==15) {
#if DW2_REGION >= DW2_REGION_US
        if(colored==1)name=(char*)sonken_nameC;
        else name=(char*)sonken_name;
#else
        if(colored==1)name="\x91\xb7\x8c\x98\x1b\x46\x33\x8c\x52";
        else name="\x91\xb7\x8c\x98\x8c\x52";
#endif
    }
    return name;
}
