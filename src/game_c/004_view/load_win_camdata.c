#include "region.h"
/* France and Germany: the disc data after the European files starts 0xf2c / 0xe44 sectors later. */
#if DW2_REGION == DW2_REGION_FR
#define FRDE_SEC(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define FRDE_SEC(n) ((n) + 0xe44)
#else
#define FRDE_SEC(n) (n)
#endif
/* Sector of the lose-camera data (load_win_camdata): moved on the US disc. */
#if DW2_REGION >= DW2_REGION_EU
#define LOSE_CAM_SECTOR FRDE_SEC(0xe430)
#elif DW2_REGION >= DW2_REGION_US
#define LOSE_CAM_SECTOR 0xebc7
#else
#define LOSE_CAM_SECTOR 0xecab
#endif
typedef unsigned char u8;
extern u8 CharBuff[],maindata[],gModelData[],gMotionData[];
extern int Now_y,Now_x,Now_wide,Sp_cnt;
extern unsigned int *Cbp;
extern void *pWinCamData,*pLoseCamData,*gPlayerMotion;
extern int _nWinCam[][2];
extern void *sec_read(int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned long long load_tim(void *,unsigned short,unsigned short,int,int,int);   /* as defined */
#else
extern int load_tim(void *,int,int,int,int,int);
#endif
extern void free(void *);
extern void FreeModelData(void *),FreeMotionData(void *),FreeDispBuffer(void),release_event_motion(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* (PC: the sprites' GIF tag's NLOOP not kept: flush_dprint's reader, legacy slot_B_gifrefs open_GifPk_Ref_spritex,
   takes the count as its argument and the sprites from the second quadword) */
void init_dprint(int index){unsigned int*p=(unsigned int*)(CharBuff+index*12816);Now_y=0;Now_x=0;Now_wide=16;Sp_cnt=0;Cbp=p;}
#else
void init_dprint(int index){unsigned int*p=(unsigned int*)(CharBuff+index*12816);Now_y=0;Now_x=0;Now_wide=16;Sp_cnt=0;Cbp=p;*p&=0xffff8000;}
#endif
void load_win_camdata(void){int n=maindata[0x3e90];pWinCamData=sec_read(_nWinCam[n][0],_nWinCam[n][1]);pLoseCamData=sec_read(LOSE_CAM_SECTOR,1);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
unsigned long long init_model_texture(int *file,int a,int b){void *data=sec_read(file[0],file[1]);unsigned long long result=load_tim(data,0,0,a,b,0);free(data);return result;}   /* PC: load_tim's whole TEX0, as the EE returned it in $v0 and the callers read it */
#else
int init_model_texture(int *file,int a,int b){void *data=sec_read(file[0],file[1]);int result=load_tim(data,0,0,a,b,0);free(data);return result;}
#endif
