#include "region.h"
#if DW2_REGION >= DW2_REGION_US
/* US: 40 KB IOP buffer, banks placed on 2048-byte boundaries in it. */
#define SND_IOP_HEAP 0xa000
#define SND_BRIEF_IOP 0x1800
#define SND_IOP_ROUND(x) (((int)(x)+2047)/2048*2048)
#else
#define SND_IOP_HEAP 30000
#define SND_BRIEF_IOP 0x1040
#define SND_IOP_ROUND(x) (x)
#endif
#if DW2_REGION >= DW2_REGION_EU
#define SND_MOVIE_COUNT 18              /* EU: slti v0,s3,18; sMovieInfo is 144 bytes */
#else
#define SND_MOVIE_COUNT 17
#endif
typedef unsigned int U;
typedef struct {int core;U mask;short left,right;int delay,feedback;short depthleft,depthright;} EffectAttr;
typedef struct {U lsn,size;char name[16];unsigned char date[8];} FileInfo;
typedef struct SoundFile {
    unsigned int sector, size;
    unsigned int reserved[2];
} SoundFile;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the sector number fills the name's whole word, so that msPlayMovie's pointer view of it (MovieInfo.path,
   handed to koeiPlayMovie) is the number on x86-64 too (sMovieInfo is typed: 057_movie/_data.c) */
typedef union {char*name;__UINTPTR_TYPE__ lsn;} MovieId;
#else
typedef union {char*name;U lsn;} MovieId;
#endif
typedef struct {MovieId id;U size;} Movie;
typedef struct Bank {
    unsigned int count, first_voice;
    char *iop;
    unsigned int spu;
} Bank;
extern int g_fInitialized,g_fMonoral,g_fBgmEnable,g_fSeEnable,g_iBgmVolume,stageNo,selectPlayer;
extern U g_seLocation,g_bgmLocation,uSndBatchCnt;
extern char*pSeName,*pBgmName,*pIOPbuffer;
extern U gBgmReq[4],snd_init_batch[];
extern Movie sMovieInfo[SND_MOVIE_COUNT];
extern Bank bankData[7];
extern const SoundFile msMenuHdFile[6], msMenuBdFile[6];
extern SoundFile msCommonHdFile[4], msCommonBdFile[4];
extern SoundFile msEnvHdFile[8], msEnvBdFile[8];
extern SoundFile msPlHdFile[28], msPlBdFile[28];
extern int kesSndInit(int),kesSndHSynReserveVoice(int,int,int),koeiAdsInit(int),sceSifInitIopHeap(void),koeiAdsAlloc(int,int,int,int),koeiAdsDefChannel(int,int,int,int),kesSndHSynSetEffectAttr(int,EffectAttr*),kesSndSdProcBatch(int,void*,U),sceCdSearchFile(FileInfo*,char*),koeiAdsStop(int),koeiAdsSetVolume(int,int);
extern void*sceSifAllocIopHeap(U);
extern void kSndWrapSetMasterVolume(int),msSeAllOff(void),msSeSetVolume(int),set_movie_abortfunc(void*),set_movie_appfunc(void*),FlushSndReq(int);
int InitSnd(int mode){
 int result,i;EffectAttr attr;FileInfo file;
 if(!g_fInitialized){
  result=kesSndInit(0);if(result<0)return result;
  kSndWrapSetMasterVolume(0);
  result=kesSndHSynReserveVoice(1,0,0xc00000);if(result<0)return result;
  result=koeiAdsInit(1);if(result<0)return result;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  pIOPbuffer=(char*)0x00100000;  /* PC: no IOP heap; only a name the sound code keeps the banks by (port/src/audio.c) */
#else
  sceSifInitIopHeap();pIOPbuffer=sceSifAllocIopHeap(SND_IOP_HEAP);if(!pIOPbuffer)return -1;
#endif
  result=koeiAdsAlloc(1,0x5010,0x800,0x20);if(result<0)return result;
  result=koeiAdsDefChannel(1,1,22,23);if(result<0)return result;
  attr.core=0;attr.mask=0x103;attr.right=20000;attr.left=20000;attr.feedback=0;attr.delay=0;attr.depthright=0xfff;attr.depthleft=0xfff;
  kesSndHSynSetEffectAttr(1,&attr);
  attr.core=1;attr.mask=0x100;attr.right=0;attr.left=0;attr.depthright=0;attr.depthleft=0;
  kesSndHSynSetEffectAttr(1,&attr);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  /* PC: the SPU's set-up is the mixer's own (port/src/audio.c): no register list */
#else
  kesSndSdProcBatch(1,snd_init_batch,11);
#endif
  sceCdSearchFile(&file,pSeName);g_seLocation=file.lsn;
  sceCdSearchFile(&file,pBgmName);g_bgmLocation=file.lsn;
  for(i=0;i<SND_MOVIE_COUNT;i++){if(!sceCdSearchFile(&file,sMovieInfo[i].id.name))break;sMovieInfo[i].id.lsn=file.lsn;sMovieInfo[i].size=file.size;}
  g_fInitialized=1;
 }else{kSndWrapSetMasterVolume(0);uSndBatchCnt=0;gBgmReq[0]=0;koeiAdsStop(1);msSeAllOff();}
 g_fMonoral=0;g_fBgmEnable=1;g_fSeEnable=1;g_iBgmVolume=0;
 koeiAdsSetVolume(1,0);msSeSetVolume(0);
 bankData[0].iop=pIOPbuffer+0x800;bankData[0].spu=0x26010;
#if DW2_REGION >= DW2_REGION_US
 if(mode==0){int j=0;for(i=0;i<3;i++,j++){bankData[j+1].spu=bankData[j].spu+msMenuBdFile[j].size;bankData[j+1].iop=bankData[j].iop+SND_IOP_ROUND(msMenuHdFile[j].size);}}
#else
 if(mode==0){int j=0;for(i=2;i>=0;i--,j++){bankData[j+1].spu=bankData[j].spu+msMenuBdFile[j].size;bankData[j+1].iop=bankData[j].iop+msMenuHdFile[j].size;}}
#endif
 else if(mode==1){bankData[1].iop=pIOPbuffer+SND_BRIEF_IOP;bankData[1].spu=0x4a530;}
 else{int j;for(j=0;j<6;j++){U h,b;if(j<4){b=msCommonBdFile[j].size;h=msCommonHdFile[j].size;}else if(j==4){b=msEnvBdFile[stageNo].size;h=msEnvHdFile[stageNo].size;}else{b=msPlBdFile[selectPlayer].size;h=msPlHdFile[selectPlayer].size;}bankData[j+1].spu=bankData[j].spu+b;bankData[j+1].iop=bankData[j].iop+SND_IOP_ROUND(h);}}
 set_movie_abortfunc(0);set_movie_appfunc(0);FlushSndReq(1);return 0;
}
