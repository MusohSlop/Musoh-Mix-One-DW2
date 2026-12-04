#pragma interface
extern "C" void sceVu0CopyMatrix(float(*)[4],const float(*)[4]),sceVu0CopyVector(void*,const void*);
extern "C" const float g_fPI;
typedef float MatrixRaw[4][4];
struct CMatrix{MatrixRaw v __attribute__((aligned(16)));CMatrix(const CMatrix&);operator MatrixRaw&();};
inline CMatrix::CMatrix(const CMatrix&o){sceVu0CopyMatrix(v,const_cast<CMatrix&>(o));}
inline CMatrix::operator MatrixRaw&(){return v;}
struct Model{char pad[512];CMatrix matrix;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Owner{char dw2_a0[0] __attribute__((aligned(16)));char pad[0x130];Model*model[4];int index;};
#else
struct Owner{char pad[264];Model*model[4];int index;};
#endif
struct Particle{float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
struct Info{unsigned char type;char pad[3];Owner*owner;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct Effect{char pad[52000];int index;Info info[20];char pad2[24];Particle plane[20];};
#else
struct Effect{char pad[51344];int index;Info info[20];char pad2[12];Particle plane[20];};
#endif
extern "C" void UpdatePlane__9CEffect3D(Effect*s){Particle*p=s->plane;Info*info=s->info;for(int i=0;i<20;i++,p++,info++){if(p->size<=0.0f)continue;if(!p->alpha)continue;switch(info->type){case 0:{float size=p->size-0.5f;float rot=p->rot,pi=g_fPI;p->alpha--;p->size=size;if(rot<pi)p->rot=rot+pi*0.1f;else p->rot=-pi;}break;case 1:{if(info->owner){Owner*o=info->owner;CMatrix m=o->model[o->index]->matrix;sceVu0CopyVector(p->pos,m[3]);}float rot=p->rot,pi=g_fPI;p->alpha-=4;if(rot<pi)p->rot=rot+pi*0.05f;else p->rot=-pi;}break;case 2:p->size-=0.4f;p->alpha--;break;case 3:{if(info->owner){Owner*o=info->owner;CMatrix m=o->model[o->index]->matrix;sceVu0CopyVector(p->pos,m[3]);}float rot=p->rot,pi=g_fPI;p->alpha-=4;if(rot<pi)p->rot=rot+pi*0.05f;else p->rot=-pi;}break;}}}
