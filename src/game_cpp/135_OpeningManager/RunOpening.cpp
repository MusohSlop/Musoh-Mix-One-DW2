#include "region.h"
#include "platform.h"
#if DW2_PLATFORM == DW2_PLATFORM_PC
#include "dw2_render.h"
#endif
/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D349.cpp (wave 2, n5c). */
typedef unsigned int U;typedef unsigned long long U64;
struct Opening348{int words[53],canStart;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the last word holds the grabbed image's pointer (legacy slot_E09/E22 GrayOut: memalign'd), 8 bytes */
class CGrayOut{public:int width,height,state,rate;void *pad;int Active()const{return state!=-1;}CGrayOut(int,int);~CGrayOut();int Init();void Clear();int IsGrayStart();void GrayGetScene(short);void GrayOut(short);};
#else
class CGrayOut{public:int width,height,state,rate,pad;int Active()const{return state!=-1;}CGrayOut(int,int);~CGrayOut();int Init();void Clear();int IsGrayStart();void GrayGetScene(short);void GrayOut(short);};
#endif
struct Scene348{virtual~Scene348();virtual void Graphics();virtual void Unknown24();virtual void Release();virtual void Unknown40();virtual void Unknown48();virtual int Update();virtual U*Render(U*);virtual void Unknown72();virtual void Setup(Opening348*);virtual void Finish();};
struct View348{char pad[192];int flag;char tail[44];};
struct Disp348{char pad[16];U frame;char tail[20];};
struct DBuff348{Disp348 disp[2];char tail[480];Disp348&Display(int i){return disp[i];}};
extern Scene348*_16_GLOBAL_$N$g_pad$g_pScene,*_16_GLOBAL_$N$g_pad$g_sceneTable[11];extern Scene348 _16_GLOBAL_$N$g_pad$g_scene00;
extern int _16_GLOBAL_$N$g_pad$nOffsetX,_16_GLOBAL_$N$g_pad$nOffsetY,_16_GLOBAL_$N$g_pad$g_nScreenHeight,g_nSceneID,g_nActiveBuff,_16_GLOBAL_$N$g_pad$g_nWaitCount,_16_GLOBAL_$N$g_pad$g_nVSyncHandlerID;
extern volatile int _16_GLOBAL_$N$g_pad$g_nVSyncCount;
extern U*_16_GLOBAL_$N$g_pad$g_pDisplayList[2],*g_pDmaVif;extern char g_pad[];extern DBuff348 g_gsDBuff;extern View348 _16_GLOBAL_$N$g_pad$g_viewInfo;
extern "C" int InitOpening__16_GLOBAL_$N$g_padv(),sceGsSyncPath(int,unsigned short),sceGsSyncV(int),IsPushStart__6CKzPad(void*),IsPushBatsu__6CKzPad(void*);
extern "C" int sceDmaReset(int), sceGsSwapDBuff(void*, int), kSndWrapBGMvolume(int), kSndWrapBGMplay(unsigned int, int), kSndWrapBGMstop();
extern "C" int InitSound(int, int, int), DisableIntc(int), RemoveIntcHandler(int, int);
extern "C" void msSeOn(unsigned int, unsigned int, unsigned char, unsigned char, unsigned char);
extern "C" void LoadBankSet(int),kSndWrapFlush(int),Update__6CKzPad(void*),sceVpu0Reset(),sceGsResetPath(),sceGsSetHalfOffset(void*,short,short,short),g_FeedBackPCRTC__Fi(int),FlushCache(int),sceDmaSend(void*,void*),g_SetActiveBuffForEffect__Fii(int,int),ForceBreak__Fv(),ClearScreen__16_GLOBAL_$N$g_padUc(unsigned char),MEMFREE(void*);
static inline unsigned short Field349(U64 value){return value;}
static inline short Frame348(unsigned value){return(value&511)<<5;}
extern "C" int Read__6CKzPad(void*);
#if DW2_PLATFORM == DW2_PLATFORM_PC
/* PC: the port is told while the opening runs (port/src/gs_gpu.h dw2_pc_opening), on every way out. */
extern "C" void dw2_pc_opening(int on);
struct PcOpeningRuns { PcOpeningRuns() { dw2_pc_opening(1); } ~PcOpeningRuns() { dw2_pc_opening(0); } };
/* PC: the opening is made for one step every vertical blank, 3690 of them, as long as its music. The PS2 keeps
   that pace; a PC that takes longer over a picture now and then would fall behind the music for good (the loop
   below waits for the next blank and carries on from where it was). So the blanks a picture overran are counted
   here, and for each of them one step is taken without its picture: the scene is updated and its display list
   built as always, but not sent, and nothing waits. The next picture then shows the scene where it belongs.
   (While a picture stands and turns grey the scene goes on underneath, and is kept in time the same way: the
   grey then takes a blank longer.) Not without limit: a machine too slow for the steps themselves falls behind. */
static int pcBlanksOwed;                   /* in fifths of a vertical blank */
static int pcLockstep = -1;                /* DW2_LOCKSTEP: every step drawn, none caught up (the catch-up counts real time) */
extern "C" char *getenv(const char *);
static unsigned pcPalSteps;
#if DW2_PAL
#define PC_STEP_FIFTHS 6                   /* a European step is a fiftieth of a second: 6/5 of the PC's blank */
#else
#define PC_STEP_FIFTHS 5
#endif
extern "C" void dw2_pc_opening_step(int drawn);
extern "C" void dw2_pc_idle(void);
/* PC: the step's display list names the frame's command list (port/src/render.c): begun before the scene records into it */
extern "C" void r_list_begin(void *base, unsigned int bytes);
extern "C" void r_send(int chan, const void *tag);
#endif
extern "C" int RunOpening(Opening348*info,int offsetX,int offsetY){
#if DW2_PLATFORM == DW2_PLATFORM_PC
#if DW2_REGION >= DW2_REGION_EU && !DW2_PAL
 /* PC, a European disc built with the US timing throughout: its opening is made for 50 steps a second (its
    motions and camera paths have 5/6 of the US frames) and does not run on that timing; it is left out, as
    "could not start", and the demo follows. (The PC link builds the opening's own code with the European timing,
    DW2_PAL: then it runs, 50 steps a second, below.) */
 return -1;
#endif
 PcOpeningRuns pcOpeningRuns;
 pcBlanksOwed=0;
 if(pcLockstep<0)pcLockstep=getenv("DW2_LOCKSTEP")!=0;
#endif
 _16_GLOBAL_$N$g_pad$nOffsetX=offsetX;_16_GLOBAL_$N$g_pad$nOffsetY=offsetY;
 int aborted=0;bool done=false;CGrayOut gray(640,_16_GLOBAL_$N$g_pad$g_nScreenHeight);
 _16_GLOBAL_$N$g_pad$g_viewInfo.flag=0;
 if(!gray.Init())return 0;
 if(!InitOpening__16_GLOBAL_$N$g_padv()){_16_GLOBAL_$N$g_pad$g_pScene->Release();return -1;}
 InitSound(0,0,2);LoadBankSet(2);_16_GLOBAL_$N$g_pad$g_pScene->Setup(info);int running=1;
 do{
  kSndWrapFlush(1);
#if DW2_REGION >= DW2_REGION_US
  Read__6CKzPad(g_pad); /* SLUS_200.79 polls with CKzPad::Read */
#else
  Update__6CKzPad(g_pad);
#endif
  
  if((info->canStart&&IsPushStart__6CKzPad(g_pad))||(!info->canStart&&IsPushBatsu__6CKzPad(g_pad))){aborted=1;done=true;_16_GLOBAL_$N$g_pad$g_pScene->Finish();}
  else{
   if(!running){
    _16_GLOBAL_$N$g_pad$g_pScene->Finish();g_nSceneID++;
    if(g_nSceneID==1){kSndWrapBGMvolume(0x2fff);kSndWrapBGMplay(11,0);}
    if(g_nSceneID>10){done=true;continue;}
    _16_GLOBAL_$N$g_pad$g_pScene=_16_GLOBAL_$N$g_pad$g_sceneTable[g_nSceneID];_16_GLOBAL_$N$g_pad$g_pScene->Setup(info);
   }
   running=_16_GLOBAL_$N$g_pad$g_pScene->Update();
#if DW2_PLATFORM == DW2_PLATFORM_PC
   r_list_begin(_16_GLOBAL_$N$g_pad$g_pDisplayList[g_nActiveBuff],0x80000);
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
   _16_GLOBAL_$N$g_pad$g_pScene->Render(_16_GLOBAL_$N$g_pad$g_pDisplayList[g_nActiveBuff]);   /* PC: recorded into the step's list; nothing written into it */
#else
   U*p=_16_GLOBAL_$N$g_pad$g_pScene->Render(_16_GLOBAL_$N$g_pad$g_pDisplayList[g_nActiveBuff]);p[0]=0x70000000;p[1]=0;p[2]=0;p[3]=0;
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
   if(pcBlanksOwed>=PC_STEP_FIFTHS&&!pcLockstep){pcBlanksOwed-=PC_STEP_FIFTHS;dw2_pc_opening_step(0);continue;}
   dw2_pc_opening_step(1);
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
   r_sync(0);                 /* PC: the renderer's wait for the drawing; it never fails */
#else
   if(sceGsSyncPath(0,0)<0){sceDmaReset(1);sceVpu0Reset();sceGsResetPath();}
#endif
   int count=_16_GLOBAL_$N$g_pad$g_nVSyncCount;
#if DW2_PLATFORM == DW2_PLATFORM_PC
   /* PC: the wait for the vertical blank gives the processor away meanwhile (port/src/platform.c) */
   while(count==_16_GLOBAL_$N$g_pad$g_nVSyncCount||_16_GLOBAL_$N$g_pad$g_nVSyncCount>0){dw2_pc_idle();}
#else
   while(count==_16_GLOBAL_$N$g_pad$g_nVSyncCount||_16_GLOBAL_$N$g_pad$g_nVSyncCount>0){}
#endif
   /* FAKEMATCH: not a device; the volatile is the real GS CSR MMIO read (FIELD, bit 13), tagged for the gate. */
#if DW2_PLATFORM == DW2_PLATFORM_PC
   short field=r_display_field();   /* PC: the renderer's display (port/src/display.c) */
   r_half_offset((char*)&g_gsDBuff+(g_nActiveBuff?96:336),0x800,0x800,field);
#else
   short field=(*(volatile U64*)0x12001000>>13)&1;
   sceGsSetHalfOffset((char*)&g_gsDBuff+(g_nActiveBuff?96:336),0x800,0x800,field);
#endif
   if(gray.IsGrayStart()){gray.GrayGetScene(Frame348(g_gsDBuff.Display(g_nActiveBuff).frame));g_pDmaVif[0]|=0x40;}
   if(gray.Active())gray.GrayOut(Frame348(g_gsDBuff.Display(g_nActiveBuff).frame));
#if DW2_PLATFORM == DW2_PLATFORM_PC
   if(_16_GLOBAL_$N$g_pad$g_nVSyncCount<0){pcBlanksOwed-=5*_16_GLOBAL_$N$g_pad$g_nVSyncCount;if(pcBlanksOwed>30)pcBlanksOwed=30;}
#endif
   _16_GLOBAL_$N$g_pad$g_nVSyncCount=_16_GLOBAL_$N$g_pad$g_nWaitCount;
#if DW2_PLATFORM == DW2_PLATFORM_PC && DW2_PAL
   /* PC, a European disc: 50 steps a second on the PC's 60 vertical blanks: every fifth step waits one more */
   if(++pcPalSteps%5==0)_16_GLOBAL_$N$g_pad$g_nVSyncCount++;
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
   g_FeedBackPCRTC__Fi(g_nActiveBuff);r_dbuff1_swap(&g_gsDBuff,g_nActiveBuff);
#else
   g_FeedBackPCRTC__Fi(g_nActiveBuff);FlushCache(0);sceGsSwapDBuff(&g_gsDBuff,g_nActiveBuff);
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
   r_sync(0);                 /* PC: the renderer's wait for the drawing; it never fails */
#else
   if(sceGsSyncPath(0,0)<0){sceDmaReset(1);sceVpu0Reset();sceGsResetPath();}
#endif
#if DW2_PLATFORM == DW2_PLATFORM_PC
   if(!gray.Active()){r_send(0,_16_GLOBAL_$N$g_pad$g_pDisplayList[g_nActiveBuff]);}
#else
   if(!gray.Active()){FlushCache(0);sceDmaSend(g_pDmaVif,_16_GLOBAL_$N$g_pad$g_pDisplayList[g_nActiveBuff]);}
#endif
   g_nActiveBuff^=1;g_SetActiveBuffForEffect__Fii(field,g_nActiveBuff);
  }
 }while(!done);
#if DW2_PLATFORM == DW2_PLATFORM_PC
 r_sync(0);
#else
 FlushCache(0);sceGsSyncPath(0,0);
#endif
 if(_16_GLOBAL_$N$g_pad$g_pScene==&_16_GLOBAL_$N$g_pad$g_scene00)ForceBreak__Fv();
 gray.Clear();DisableIntc(2);RemoveIntcHandler(2,_16_GLOBAL_$N$g_pad$g_nVSyncHandlerID);_16_GLOBAL_$N$g_pad$g_pScene->Release();
 if (aborted) {
  kSndWrapBGMstop();
  msSeOn(8,info->canStart?2:4,112,64,60);
  kSndWrapFlush(1);
#if DW2_PLATFORM == DW2_PLATFORM_PC
  r_vsync();
#else
  sceGsSyncV(0);
#endif
  ClearScreen__16_GLOBAL_$N$g_padUc(0);
  if (info->canStart)
#if DW2_PLATFORM == DW2_PLATFORM_PC
   for (int i = 0; i < 15; i++) r_vsync();
#else
   for (int i = 0; i < 15; i++) sceGsSyncV(0);
#endif
 }
 {
  U *displayList = _16_GLOBAL_$N$g_pad$g_pDisplayList[0];
  int result = aborted;
  aborted = 0;
  MEMFREE(displayList);
  _16_GLOBAL_$N$g_pad$g_pDisplayList[0] = 0;
  return result;
 }
}
