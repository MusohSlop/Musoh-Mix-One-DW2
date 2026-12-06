typedef unsigned char u8;
extern u8 maindata[];
extern int GdMrGageLen;
extern u8 gPlayerData[];
extern int MKNJ_NameDisp;
extern int IMES_InfoCash;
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void MKNJ_MoveName(void){void *p=*(void **)(gPlayerData+(__SIZEOF_POINTER__ == 8 ? 40 : 36));if(*(int *)((u8*)p+(__SIZEOF_POINTER__ == 8 ? 0x1c4 : 0x194))&0x200)MKNJ_NameDisp=!MKNJ_NameDisp;}
#else
void MKNJ_MoveName(void){void *p=*(void **)(gPlayerData+36);if(*(int *)((u8*)p+0x194)&0x200)MKNJ_NameDisp=!MKNJ_NameDisp;}
#endif
void EINF_SetBan(float *position,int kind){EInf_BanMan.position[0]=position[0];EInf_BanMan.active=1;EInf_BanMan.time=16;EInf_BanMan.position[1]=position[1];EInf_BanMan.kind=kind;EInf_BanMan.position[2]=position[2];EInf_BanMan.position[3]=position[3];}
void EINF_MoveBan(void){if(EInf_BanMan.active){EInf_BanMan.time--;EInf_BanMan.frame++;if(EInf_BanMan.time<=0)EInf_BanMan.active=0;}}
void CRYSTAL_SetCrystal(int index,int kind,float *a,float*b,float*c){Crystal *p=CrystalManage+index;p->a[0]=a[0];p->active=1;p->kind=kind;p->a[1]=a[1];p->a[2]=a[2];p->a[3]=a[3];p->b[0]=b[0];p->b[1]=b[1];p->b[2]=b[2];p->b[3]=b[3];p->c[0]=c[0];p->c[1]=c[1];p->c[2]=c[2];p->c[3]=c[3];}
