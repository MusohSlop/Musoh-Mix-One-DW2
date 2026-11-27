#include "region.h"
/* Sector of the lose-camera data (load_win_camdata): moved on the US disc. */
#if DW2_REGION >= DW2_REGION_EU
#define LOSE_CAM_SECTOR 0xe430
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
extern int load_tim(void *,int,int,int,int,int);
extern void free(void *);
extern void FreeModelData(void *),FreeMotionData(void *),FreeDispBuffer(void),release_event_motion(void);
void init_dprint(int index){unsigned int*p=(unsigned int*)(CharBuff+index*12816);Now_y=0;Now_x=0;Now_wide=16;Sp_cnt=0;Cbp=p;*p&=0xffff8000;}
void load_win_camdata(void){int n=maindata[0x3e90];pWinCamData=sec_read(_nWinCam[n][0],_nWinCam[n][1]);pLoseCamData=sec_read(LOSE_CAM_SECTOR,1);}
int init_model_texture(int *file,int a,int b){void *data=sec_read(file[0],file[1]);int result=load_tim(data,0,0,a,b,0);free(data);return result;}
