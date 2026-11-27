#include "region.h"
/* France and Germany: the disc data after the European files starts 0xf2c / 0xe44 sectors later. */
#if DW2_REGION == DW2_REGION_FR
#define FRDE_SEC(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define FRDE_SEC(n) ((n) + 0xe44)
#else
#define FRDE_SEC(n) (n)
#endif
#if DW2_REGION >= DW2_REGION_US
#define EVE_MESSAGE_SECTOR 0xec6b
#define EVE_MESSAGE_COUNT 7
#define EVE_MESSAGE2_SECTOR 0xec72
#if DW2_REGION >= DW2_REGION_EU
#define BRI_SE_MODE 0x66dc /* 060_briefing.h: SLES_500.57 256-byte text buffers move it 0xc0 more (BRI_MID 0xc4) */
#else
#define BRI_SE_MODE 0x661c /* 060_briefing.h: 0x6468..0x6698 move +4 in the US (BRI_MID) */
#endif
#else
#define EVE_MESSAGE_SECTOR 0xed4f
#define EVE_MESSAGE_COUNT 5
#define EVE_MESSAGE2_SECTOR 0xed54
#define BRI_SE_MODE 0x6618
#endif
#if DW2_REGION >= DW2_REGION_EU
#undef EVE_MESSAGE_SECTOR
#undef EVE_MESSAGE2_SECTOR
#define EVE_MESSAGE_SECTOR FRDE_SEC(0xe4d4)
#define EVE_MESSAGE2_SECTOR FRDE_SEC(0xe4db)
#endif
typedef unsigned long long u64;
extern unsigned char *brbuf;
extern void msSeOn(int,int,int,int,int),msSeOnMenu(int,int);
void briefing_se(int id,unsigned char volume){if(*(int*)(brbuf+BRI_SE_MODE)==1)msSeOn(8,id,volume,64,60);else msSeOnMenu(id,volume);}
struct EventData27 {unsigned char pad[0x7c8];void *data[2];unsigned char tail[48];};
extern struct EventData27 _sMotEveData;
extern void *sec_read(int,int);
extern void free(void *);
void g_ReadEventMessageData(void){_sMotEveData.data[0]=sec_read(EVE_MESSAGE_SECTOR,EVE_MESSAGE_COUNT);_sMotEveData.data[1]=sec_read(EVE_MESSAGE2_SECTOR,4);}
void g_CloseEventMessageData(void){int i;void **p=_sMotEveData.data;for(i=1;i>=0;i--,p++){if(*p){free(*p);*p=0;}}}
extern u64 pad_tr;
extern void check_pad_data(void),kSndWrapFlush(int);
int movie_skip_key(void){int result=0;check_pad_data();if(pad_tr&8){msSeOnMenu(4,112);kSndWrapFlush(1);result=1;}return result;}
struct Clut27 {u64 clut;unsigned char pad[24];};
extern struct Clut27 *gulClutData;
extern u64 sprt_tex0;
extern void init_spritex(void*,u64,int),init_gourtex(void*,u64,int);
void g_init_SpriTex(void *obj,int index){u64 tex=(sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[index].clut>>6)<<37);init_spritex(obj,tex,1);}
void g_init_GourTex(void *obj,int index){u64 tex=(sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[index].clut>>6)<<37);init_gourtex(obj,tex,1);}
extern void g_set_Matrix(void*,float*,float*,float);
void g_init_MatRotPos(void *mat,float *rot,float *pos){rot[0]=0;rot[1]=0;rot[2]=0;rot[3]=1;pos[0]=0;pos[1]=0;pos[2]=0;pos[3]=1;g_set_Matrix(mat,rot,pos,1);}
extern int gScreenX,gScreenY;
void g_ivector_ADD_gScreen(int *v){v[0]+=gScreenX;v[1]+=gScreenY;v[2]+=gScreenX;v[3]+=gScreenY;}
struct EventMotion27 {int a;void *p;int b,c;};
extern struct EventMotion27 gEventMotion;
void release_event_motion(void){if(gEventMotion.p)free(gEventMotion.p);}
