typedef unsigned char u8;
struct Particle {float pos[4],vel[4],size,rot;u8 alpha;char pad[7];};
struct PlaneInfo{u8 type;char pad[3];void*owner;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect{char pad[52000];int index;struct PlaneInfo info[20];char pad2[24];struct Particle plane[20];};
#else
struct Effect{char pad[51344];int index;struct PlaneInfo info[20];char pad2[12];struct Particle plane[20];};
#endif
extern void sceVu0CopyVector(void*,const void*);
void SetPlane__9CEffect3DPfiP13CBaseModelObj(struct Effect*s,float*p,int type,void*owner){struct Particle*d=&s->plane[s->index];sceVu0CopyVector(d->pos,p);switch(type){case 0:d->alpha=10;d->size=10;d->rot=0;s->info[s->index].type=0;s->info[s->index].owner=0;break;case 1:d->alpha=128;d->size=5;d->rot=0;s->info[s->index].type=1;s->info[s->index].owner=owner;break;case 2:d->alpha=10;d->size=10;d->rot=0;s->info[s->index].type=2;s->info[s->index].owner=0;break;case 3:d->alpha=128;d->size=3;d->rot=0;s->info[s->index].type=3;s->info[s->index].owner=owner;break;}if(s->index<19)s->index++;else s->index=0;}
