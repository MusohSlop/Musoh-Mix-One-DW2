struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect {char pad[9732];int index;char pad2[8];struct Particle smoke[400];};
#else
struct Effect {char pad[9716];int index;char pad2[8];struct Particle smoke[400];};
#endif
extern void sceVu0CopyVector(void*,const void*),sceVu0Normalize(void*,const void*);
extern float sceVu0InnerProduct(const void*,const void*);
extern int rand(void);
void SetSmoke__9CEffect3DPfUc(struct Effect*s,float*pos,unsigned char type){struct Particle*d=&s->smoke[s->index];float sizes[2]={0.1f,0.2f};float*v=d->vel;sceVu0CopyVector(d->pos,pos);do{d->vel[0]=5-rand()%10;v[1]=-(float)(rand()%10);v[2]=5-rand()%10;v[3]=0;sceVu0Normalize(v,v);}while(sceVu0InnerProduct(v,v)==0.0f);d->alpha=128;d->size=(rand()%5+1)*sizes[type];if(s->index<399)s->index++;else s->index=0;}
