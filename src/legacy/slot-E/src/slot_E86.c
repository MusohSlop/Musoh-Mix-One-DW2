typedef unsigned char u8;
typedef struct { u8 pad[48];unsigned short count; } Player;
typedef struct { u8 pad[15920]; Player *player;u8 tail[108]; } MainData;
extern MainData maindata;
extern int KCntBackUp,KCntTimer,KCntFlushTime;
extern unsigned int KCntFlushNum;
void KCNT_MoveCount(void) {
    int count=maindata.player->count;
    if(count>9999)count=9999;
    if(KCntBackUp!=count) { KCntBackUp=count;KCntTimer=16; }
    else if(KCntTimer>0) --KCntTimer;
    if(!KCntFlushTime) { if((unsigned int)count>=KCntFlushNum) KCntFlushTime=24; }
    else if(--KCntFlushTime==0) KCntFlushNum=(count/50+1)*50;
}
