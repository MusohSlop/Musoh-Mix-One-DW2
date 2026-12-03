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
void load_win_camdata(void){int n=maindata[0x3e90];pWinCamData=sec_read(_nWinCam[n][0],_nWinCam[n][1]);pLoseCamData=sec_read(0xecab,1);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
unsigned long long init_model_texture(int *file,int a,int b){void *data=sec_read(file[0],file[1]);unsigned long long result=load_tim(data,0,0,a,b,0);free(data);return result;}   /* PC: load_tim's whole TEX0, as the EE returned it in $v0 and the callers read it */
#else
int init_model_texture(int *file,int a,int b){void *data=sec_read(file[0],file[1]);int result=load_tim(data,0,0,a,b,0);free(data);return result;}
#endif
