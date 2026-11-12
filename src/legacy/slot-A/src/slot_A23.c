typedef unsigned char u8;
extern void sceVu0CopyVector(void *,void *);
extern void sceVu0ApplyMatrix(void *,void *,void *);
extern void sceVu0DivVector(void *,void *,float);
void GetLocusEdgePosition__6CLocusiPfT2(void *self,int index,float *a,float *b){if(index<6){u8*p=(u8*)self+128+index*720;sceVu0CopyVector(a,p+640);sceVu0CopyVector(b,p+656);}}
void SetLocusEdgePosition__6CLocusiPfT2(void *self,int index,float *a,float *b){if(index<6){u8*p=(u8*)self+128+index*720;sceVu0CopyVector(p+640,a);sceVu0CopyVector(p+656,b);}}
int GetWeaponPosition__6CLocusiPf(void *self,int index,float *out){u8 *p=(u8*)self+128+index*720;if(!*(int*)(p+696))return 0;if(*(int*)(p+708)==1)sceVu0ApplyMatrix(out,p,p+672);else sceVu0ApplyMatrix(out,p,p+656);sceVu0DivVector(out,out,out[3]);return 1;}
extern unsigned int *AddChunk__15CTextureManagerPUiii(void *,unsigned int *,int,int);
extern unsigned int *_SetLocusGSReg__FPUi(unsigned int *),*_ResetLocusGSReg__FPUi(unsigned int *);
extern unsigned int *AddLocusPacket__6CLocusPUi(void *,unsigned int *);
unsigned int *AddChunkAlphaPacket__6CLocusPUiP15CTextureManager(void *self,unsigned int *p,void *manager){p=AddChunk__15CTextureManagerPUiii(manager,p,12,0);p=_SetLocusGSReg__FPUi(p);p=AddLocusPacket__6CLocusPUi(self,p);return _ResetLocusGSReg__FPUi(p);}
