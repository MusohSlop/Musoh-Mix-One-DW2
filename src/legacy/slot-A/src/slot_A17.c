typedef unsigned char u8;
extern u8 maindata[];
extern int GdMrGageLen;
extern u8 gPlayerData[];
extern int MKNJ_NameDisp;
extern unsigned int IMES_InfoCash;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the position 16-aligned as IMES_DrawInfo has it (ImesInfo: at 0x20, 48 bytes an info on x86-64) */
typedef struct {int active,kind,time;void *owner;float position[4] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4)));} Info;
#else
typedef struct {int active,kind,time;void *owner;float position[4];} Info;
#endif
extern Info IMES_InfoMan[];
typedef struct {int active,time,kind,frame;float position[4];} Ban;
extern Ban EInf_BanMan;
typedef struct {int active,kind,unused[2];float a[4],b[4],c[4];} Crystal;
extern Crystal CrystalManage[];
extern void MEMFREE(void *);
extern int *g_pDisplayInfo;
extern void MakePacket__7CSprite(void *);
void GDISP_MoveMorale(void){int *p=(int *)(maindata+0x3e30);int n=p[10];int d=n+p[11];if(d<=0)d=1;GdMrGageLen=(unsigned int)(n*144)/(unsigned int)d;}
void IMES_SetInfo(int kind,void *owner){Info *p=IMES_InfoMan+IMES_InfoCash;p->active=1;p->kind=kind;p->time=96;p->owner=owner;IMES_InfoCash=(IMES_InfoCash+1)%3;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the owner is a unit's frame (021_frame.h Frame): its pivot (0x150) at 0x180, its y (0x54) at 0x74 */
void IMES_MoveInfo(void){Info *p=IMES_InfoMan;int i;for(i=2;i>=0;i--,p++){if(p->active){if(--p->time<=0)p->active=0;else{float *v=(float *)((u8 *)p->owner+(__SIZEOF_POINTER__ == 8 ? 0x30 : 0));p->position[0]=v[84];p->position[1]=v[85];p->position[2]=v[86];p->position[3]=v[87];p->position[1]=*(float *)((u8*)p->owner+(__SIZEOF_POINTER__ == 8 ? 0x74 : 0x54))-160.0f;}}}}
#else
void IMES_MoveInfo(void){Info *p=IMES_InfoMan;int i;for(i=2;i>=0;i--,p++){if(p->active){if(--p->time<=0)p->active=0;else{float *v=(float *)p->owner;p->position[0]=v[84];p->position[1]=v[85];p->position[2]=v[86];p->position[3]=v[87];p->position[1]=*(float *)((u8*)p->owner+0x54)-160.0f;}}}}
#endif
void Delete__10CClothData(void *p){int kind=*(int *)p;if(kind>=3)return;if(kind<=0)return;MEMFREE(p);}
void SetPosition__7CSpriteff(void *self,float x,float y){*(float*)((u8*)self+0xe0)=x+(float)g_pDisplayInfo[2];*(float*)((u8*)self+0xe4)=y+(float)g_pDisplayInfo[3];MakePacket__7CSprite(self);}
