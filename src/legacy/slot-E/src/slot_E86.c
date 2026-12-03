typedef unsigned char u8;
typedef struct { u8 pad[48];unsigned short count; } Player;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct { u8 pad[15920]; int dw2_player_off;u8 tail[108]; } MainData;   /* the player's unit: DW2_MAIN_UNIT */
#else
typedef struct { u8 pad[15920]; Player *player;u8 tail[108]; } MainData;
#endif
extern MainData maindata;
extern int KCntBackUp,KCntTimer,KCntFlushTime;
extern unsigned int KCntFlushNum;
void KCNT_MoveCount(void) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    int count=DW2_MAIN_UNIT(Player,maindata.dw2_player_off)->count;
#else
    int count=maindata.player->count;
#endif
    if(count>9999)count=9999;
    if(KCntBackUp!=count) { KCntBackUp=count;KCntTimer=16; }
    else if(KCntTimer>0) --KCntTimer;
    if(!KCntFlushTime) { if((unsigned int)count>=KCntFlushNum) KCntFlushTime=24; }
    else if(--KCntFlushTime==0) KCntFlushNum=(count/50+1)*50;
}
