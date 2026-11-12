typedef unsigned char u8;
extern void sceVu0RotMatrixX(void *,void *,float);
extern void sceVu0RotMatrixY(void *,void *,float);
extern void sceVu0UnitMatrix(void *);
extern void sceVu0ApplyMatrix(void *,void *,void *);
extern void sceVu0FTOI4Vector(void *,void *);
extern void UpdateLocus__6CLocus(void *);
extern void KPutsReStart(int);
extern void MakePacket__7CSprite(void *);
extern void Delete__10CClothData(void *);
extern void MEMFREE(void *);
extern void __builtin_delete(void *);
extern u8 _vt$7CCamera[];
void RotateX__7CMatrixf(void *self,float angle){sceVu0RotMatrixX(self,self,angle);}
void RotateY__7CMatrixf(void *self,float angle){sceVu0RotMatrixY(self,self,angle);}
void Unit__7CMatrix(void *self){sceVu0UnitMatrix(self);}
void __aml__7CVectorRC7CMatrix(void *self,void *matrix){sceVu0ApplyMatrix(self,matrix,self);}
void FTOI4__7CVectorPi(void *self,int *out){sceVu0FTOI4Vector(out,self);}
void Update__6CLocus(void *self){UpdateLocus__6CLocus(self);}
void MKNJ_EndTex(void){KPutsReStart(0);}
void SetSize__7CSpriteff(void *self,float x,float y){*(float*)((u8*)self+0xe8)=x;*(float*)((u8*)self+0xec)=y;MakePacket__7CSprite(self);}
void SetScale__7CSpriteff(void *self,float x,float y){*(float*)((u8*)self+0xe8)*=x;*(float*)((u8*)self+0xec)*=y;MakePacket__7CSprite(self);}
void AddPosition__7CSpriteff(void *self,float x,float y){*(float*)((u8*)self+0xe0)+=x;*(float*)((u8*)self+0xe4)+=y;MakePacket__7CSprite(self);}
void __dl__10CClothDataPv(void *p){Delete__10CClothData(p);}
void _$_7CCamera(void *self,int flags){*(void**)((u8*)self+0x1d0)=_vt$7CCamera;if(flags&1)__builtin_delete(self);}
