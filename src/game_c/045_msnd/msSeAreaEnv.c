extern int g_fSeEnable;
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern int kesSndProcessBatch(int,unsigned int,unsigned int *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}
static __inline__ void StopId(unsigned int channel,unsigned char id) {
 if(g_fSeEnable) {
  if(channel<8) QueueSound((channel<<25)|0x400f0000|(id<<7));
 }
}
extern int msSeIdTable[3];
static __inline__ void StopEnv(int index,unsigned char id) {
 if(id<32) {
  if((msSeIdTable[index]>>id)&1) {
   msSeIdTable[index]&=~(1U<<id);
   StopId(5,index*32+id);
  }
 }
}
static __inline__ int CheckEnv(int index,unsigned char id) {
 int result=0;
 if(id<32)if((msSeIdTable[index]>>id)&1)result=1;
 return result;
}
extern unsigned char seAreaNo;
static __inline__ unsigned int ModifyWord(unsigned int channel,unsigned int shared,unsigned char value,unsigned int operation) {unsigned int body=shared|value|operation;return channel|body;}
static __inline__ void ModifyId(unsigned int channel,unsigned char volume,unsigned char pan,unsigned char pitch,unsigned char id) {
 if(g_fSeEnable) {
  unsigned int bank=channel<<25;
  unsigned int shared=(pitch<<14)|(id<<7);
  QueueSound(ModifyWord(bank,shared,volume,0x50000000));
  QueueSound(ModifyWord(bank,shared,pan,0x60000000));
 }
}

static __inline__ void ModifyEnv(int index,unsigned char volume,unsigned char pan,unsigned char id) {
 if(id<32) {
  if((msSeIdTable[index]>>id)&1)ModifyId(5,volume,pan,60,index*32+id);
 }
}
enum {
    AREA_GRID_WIDTH = 80,
    AREA_GRID_CELLS = AREA_GRID_WIDTH * AREA_GRID_WIDTH,
    AREA_TILE_WORLD_SIZE = 1000,
    NO_AREA_TONE = 255
};
typedef unsigned char AreaToneGrid[AREA_GRID_CELLS];
extern unsigned char *pAreaSeHead;
extern int gGameMode,area_count,area_fadein;
extern unsigned char area_volume,area_maximum;
extern void PauseSeAreaEnv(void),GetViewPos(float*),msSeOnIdEnv(int,int,unsigned char,unsigned char,unsigned char);
extern int fptosi(float);
static __inline__ unsigned char AreaTone(int flags){return (flags&1)?2:((flags&2)?3:4);}
void msSeAreaEnv(void){
 float position[4] __attribute__((aligned(16)));
 const AreaToneGrid *map = (const AreaToneGrid *)pAreaSeHead;
 unsigned int index;
 unsigned char tone;
 unsigned int volume;
 unsigned int next;
 if(!map)return;
 if(gGameMode&3){PauseSeAreaEnv();return;}
 GetViewPos(position);
 index = AREA_GRID_WIDTH * fptosi(position[0] / AREA_TILE_WORLD_SIZE);
 index += fptosi(position[2] / AREA_TILE_WORLD_SIZE);
 if (index >= AREA_GRID_CELLS) return;
 tone = (*map)[index];
 if(tone&7){
  tone=AreaTone(tone);
  if(tone!=seAreaNo){
   if(seAreaNo==NO_AREA_TONE)area_fadein=1;
   if(CheckEnv(0,seAreaNo))StopEnv(0,seAreaNo);
   seAreaNo=tone;area_volume=tone==2?80:96;area_maximum=area_volume;
   volume=seAreaNo;msSeOnIdEnv(0,volume,area_volume,64,volume);area_count=0;return;
  }
  if(area_fadein){
   area_volume=0;
   if(CheckEnv(0,seAreaNo))ModifyEnv(0,0,64,seAreaNo);
   area_fadein=0;return;
  }
  {volume=area_volume;if(volume<area_maximum){
   if(!(area_count++&1)){next=volume+1;goto update_volume;}
  }}
 }else{
  if(seAreaNo==NO_AREA_TONE)return;
  {volume=area_volume;
  if(volume<16){if(CheckEnv(0,seAreaNo))StopEnv(0,seAreaNo);seAreaNo=NO_AREA_TONE;return;}
  if(!(area_count++&1)){next=volume-1;goto update_volume;}}
 }
 return;
update_volume:
 area_volume=next;{unsigned char id=seAreaNo;next=0;if(id<32)if((msSeIdTable[0]>>id)&1)next=1;}if(next)ModifyEnv(0,area_volume,64,seAreaNo);
}
