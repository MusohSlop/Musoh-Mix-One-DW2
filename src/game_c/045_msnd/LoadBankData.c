extern int g_fSeEnable;
extern unsigned char portDef[9][3];
extern unsigned int uSndBatchCnt,uSndBatchBuf[];
extern void kesSndProcessBatch(int,unsigned int,void *);
static __inline__ void QueueSound(unsigned int word) {
 if(uSndBatchCnt>=127)kesSndProcessBatch(1,uSndBatchCnt,uSndBatchBuf);
 uSndBatchBuf[uSndBatchCnt++]=word;
}

typedef struct SoundFile95 {int sector,size,pad[2];} SoundFile95;
extern SoundFile95 msCommonHdFile[],msCommonBdFile[],msMenuHdFile[],msMenuBdFile[],msBriefingHdFile[],msBriefingBdFile[],msEnvHdFile[],msEnvBdFile[],msFaHdFile[],msFaBdFile[],msPlHdFile[],msPlBdFile[];
extern struct {unsigned int count,first;int header,body;} bankData[7];
extern unsigned char menuPortDef[][3];
extern int g_seLocation,menuLoadVoice,briefingVoiceIndex[8];
extern unsigned int stageNo,selectPlayer;
extern struct {char pad[0x3e98];int side;} maindata;
extern int rand(void),kesSndLoadToMem(int,int,int,int,int,int),kesSndLoadVoice(int,int,int,int,int,int),kesSndHSynLoad(int,int,int,int,int,int,int);
static int LoadBankData(unsigned int bank,unsigned int mode)
{
 int header_sector,header_size;
 int body_size,body_sector;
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
  body_sector=msBriefingBdFile[index].sector;body_size=msBriefingBdFile[index].size;
  header_sector=msBriefingHdFile[index].sector;header_size=msBriefingHdFile[index].size;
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
 if(kesSndLoadToMem(1,0,g_seLocation,header_sector,bankData[bank].header,header_size/2048+1)<0)return -1;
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
 return 0;
}
