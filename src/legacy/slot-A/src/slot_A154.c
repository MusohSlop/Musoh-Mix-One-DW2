struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect {char pad[32788];int index;char pad2[8];struct Particle dust[20][20];};
#else
struct Effect {char pad[32132];int index;char pad2[8];struct Particle dust[20][20];};
#endif
extern void sceVu0CopyVector(void*,const void*),sceVu0Normalize(void*,const void*);
extern float sceVu0InnerProduct(const void*,const void*);
extern int rand(void);
void SetDust__9CEffect3DPf(struct Effect*s,float*pos){int i;struct Particle*d=s->dust[s->index];for(i=0;i<20;i++,d++){float*v;sceVu0CopyVector(d->pos,pos);pos[0]+=(10-rand()%20)*0.5f;pos[1]+=(10-rand()%20)*0.5f;pos[2]+=(10-rand()%20)*0.5f;do{d->vel[0]=5-rand()%10;v=d->vel;v[1]=rand()%10+5;v[2]=5-rand()%10;v[3]=0;sceVu0Normalize(v,v);}while(sceVu0InnerProduct(v,v)==0.0f);d->alpha=128;}if(s->index<19)s->index++;else s->index=0;}
