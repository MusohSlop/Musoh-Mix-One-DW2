#include "region.h"
extern int g_fSeEnable;
extern unsigned char portDef[9][3];
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}

typedef struct SoundFile95 {int sector,size,pad[2];} SoundFile95;
#if DW2_REGION >= DW2_REGION_US
/* US: two briefing voice sets of 12 banks; set 1 is chosen by LoadBankSet (msnd_sonkenf_no). */
extern int msnd_sonkenf_no;
extern SoundFile95 msBriefingHdFile[][12],msBriefingBdFile[][12];
#define BRIEFING_FILE(t,i) t[msnd_sonkenf_no][i]
#else
extern SoundFile95 msBriefingHdFile[],msBriefingBdFile[];
#define BRIEFING_FILE(t,i) t[i]
#endif
#if DW2_REGION >= DW2_REGION_US
#define HEADER_SECTORS(n) (((n)+2047)/2048)
#else
#define HEADER_SECTORS(n) ((n)/2048+1)
#endif
extern SoundFile95 msCommonHdFile[],msCommonBdFile[],msMenuHdFile[],msMenuBdFile[],msEnvHdFile[],msEnvBdFile[],msFaHdFile[],msFaBdFile[],msPlHdFile[],msPlBdFile[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the header word is InitSnd.c's Bank iop pointer: a bank is 0x18 bytes on x86-64 */
extern struct {unsigned int count,first;__INTPTR_TYPE__ header;int body;} bankData[7];
#else
extern struct {unsigned int count,first;int header,body;} bankData[7];
#endif
extern unsigned char menuPortDef[][3];
extern int g_seLocation,menuLoadVoice,briefingVoiceIndex[8];
extern unsigned int stageNo,selectPlayer;
extern struct {char pad[0x3e98];int side;} maindata;
extern int rand(void),kesSndLoadToMem(int,int,int,int,int,int),kesSndLoadVoice(int,int,int,int,int,int),kesSndHSynLoad(int,int,int,int,int,int,int);
static int LoadBankData(unsigned int bank,unsigned int mode)
{
 int header_sector,header_size;
#if DW2_REGION >= DW2_REGION_US
 int body_sector,body_size;
#else
 int body_size,body_sector;
#endif
 unsigned int i;int index,channel;
 if(bank>=7)return 0;
 uSndBatchCnt=0;
 for(channel=0;channel<9;channel++)QueueSound((channel<<25)|0x10e00000);
 if(uSndBatchCnt) {kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);uSndBatchCnt=0;}
 if(mode==0) {
  if(bank==3) {int voice=rand()%3;menuLoadVoice=voice;index=bank+voice;}
  else index=bank;
  body_sector=msMenuBdFile[index].sector;body_size=msMenuBdFile[index].size;
  header_sector=msMenuHdFile[index].sector;header_size=msMenuHdFile[index].size;
 } else if(mode==1) {
  if(bank==0)index=0;
  else {
   index=briefingVoiceIndex[stageNo]+1;
   if(stageNo==4||stageNo==6||stageNo==7)index+=maindata.side;
  }
  body_sector=BRIEFING_FILE(msBriefingBdFile,index).sector;body_size=BRIEFING_FILE(msBriefingBdFile,index).size;
  header_sector=BRIEFING_FILE(msBriefingHdFile,index).sector;header_size=BRIEFING_FILE(msBriefingHdFile,index).size;
 } else if(bank<4) {
  body_sector=msCommonBdFile[bank].sector;body_size=msCommonBdFile[bank].size;
  header_sector=msCommonHdFile[bank].sector;header_size=msCommonHdFile[bank].size;
 } else switch(bank) {
  case 4:
   body_sector=msEnvBdFile[stageNo].sector;body_size=msEnvBdFile[stageNo].size;
   header_sector=msEnvHdFile[stageNo].sector;header_size=msEnvHdFile[stageNo].size;break;
  case 5:
   body_sector=msPlBdFile[selectPlayer].sector;body_size=msPlBdFile[selectPlayer].size;
   header_sector=msPlHdFile[selectPlayer].sector;header_size=msPlHdFile[selectPlayer].size;break;
  case 6:
   body_sector=msFaBdFile[stageNo].sector;body_size=msFaBdFile[stageNo].size;
   header_sector=msFaHdFile[stageNo].sector;header_size=msFaHdFile[stageNo].size;break;
  default:return 0;
 }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {  /* PC: the bank by a handle (port/src/audio.c), not into IOP and SPU memory at bankData's addresses */
  extern int dw2_snd_bank_load(int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int);
  extern void dw2_snd_bank_bind(int,int,int,int);
  int handle=dw2_snd_bank_load(bank,g_seLocation,header_sector,HEADER_SECTORS(header_size),body_sector,body_size);
  if(handle<=0)return -1;
  if(mode<2)dw2_snd_bank_bind(bank,handle,menuPortDef[bank][0],menuPortDef[bank][1]);
  else for(i=0;i<bankData[bank].count;i++){channel=bankData[bank].first+i;dw2_snd_bank_bind(channel,handle,portDef[channel][0],portDef[channel][1]);}
  return 0;
 }
#else
 if(kesSndLoadToMem(1,0,g_seLocation,header_sector,bankData[bank].header,HEADER_SECTORS(header_size))<0)return -1;
 if(kesSndLoadVoice(1,0,g_seLocation,body_sector,bankData[bank].body,body_size)<0)return -1;
 if(mode<2) {
  channel=bank;
  if(kesSndHSynLoad(1,channel,bankData[bank].body,bankData[bank].header,0,menuPortDef[channel][0],menuPortDef[channel][1])<0)return -1;
 } else {
  for(i=0;i<bankData[bank].count;i++) {
   channel=bankData[bank].first+i;
   if(kesSndHSynLoad(1,channel,bankData[bank].body,bankData[bank].header,0,portDef[channel][0],portDef[channel][1])<0)return -1;
  }
 }
#endif
 return 0;
}
