#include "region.h"
typedef unsigned char u8;
extern int bGrayStart;
extern void __builtin_vec_delete(void *);
extern void MEMFREE(void *);
extern void *memalign(unsigned int,unsigned int);
extern void *__opRA3_A3_f__7CMatrix(const void *);
extern void sceVu0MulMatrix(void *,const void *,const void *);
extern int AddTextureFromFTX__15CTextureManagerPUI80(void *,void *);
extern int Read__2FUPCcPPUI80Pib(const char *,void **,int *,int);
extern void *Create__10CClothDataPUI80i(void *,int);
void Clear__11CPlaneData2(void *self) { if(*(void **)self) __builtin_vec_delete(*(void **)self);*(void **)self=0; }
void Clear__8CGrayOut(void *self) { void **p=(void **)((u8 *)self+16);if(*p) { MEMFREE(*p);*p=0; }bGrayStart=0; }
#if DW2_REGION >= DW2_REGION_EU /* Europe: width * height (256) pixels of 4 bytes */
int Init__8CGrayOut(void *self) { void *p=memalign(16,*(unsigned int *)self*((unsigned int *)self)[1]*4);*(void **)((u8 *)self+16)=p;return p!=0; }
#else
int Init__8CGrayOut(void *self) { void *p=memalign(16,*(unsigned int *)self*896);*(void **)((u8 *)self+16)=p;return p!=0; }
#endif
void Mult__7CMatrixRC7CMatrix(void *self,const void *matrix) { const void *p=__opRA3_A3_f__7CMatrix(matrix);sceVu0MulMatrix(self,p,self); }
void SetNextFrame__16CCollisionObjectRC13CBaseModelObji(void *self,const void *model,int frame) {
    u8 *node;
    u8 *matrices;
    *(int *)((u8 *)self+0x240)=frame;
    node=*(u8 **)((u8 *)self+0x248);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
    model=(const u8 *)model+8*(*(const int *)((const u8 *)model+0x150));
    matrices=*(u8 *const *)((const u8 *)model+0x130);
#else
    model=(const u8 *)model+4*(*(const int *)((const u8 *)model+0x118));
    matrices=*(u8 *const *)((const u8 *)model+0x108);
#endif
    sceVu0MulMatrix((u8 *)self+0x200,matrices+*(int *)node*192+128,node+32);
}
int AddTextureFromFTX__13CM2TexManagerPUI80(void *self,void *data) {
    if (!AddTextureFromFTX__15CTextureManagerPUI80(self,data)) return 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC: as slot_E09.c (this unit's copy in the US link) has it */
    if (*(int *)((u8 *)self+0x1004c)==0) *(int *)((u8 *)self+0x1004c)=*(int *)((u8 *)self+0x8000);
#else
    if (*(int *)((u8 *)self+0x8030)==0) *(int *)((u8 *)self+0x8030)=*(int *)((u8 *)self+0x4000);
#endif
    return 1;
}
void *CreateFromFile__10CClothDataPCci(const char *name,int mode) {
    void *data;
    int size=0;
    if(!Read__2FUPCcPPUI80Pib(name,&data,&size,1)) return 0;
    *(int *)data=1;
    return Create__10CClothDataPUI80i(data,mode);
}
