struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect {char pad[112];int index;char pad2[12];struct Particle spark[10][20];unsigned char sparkType;};
#else
struct Effect {char pad[96];int index;char pad2[12];struct Particle spark[10][20];unsigned char sparkType;};
#endif
extern void sceVu0Normalize(void*,const void*);
extern int rand(void);
void UpdateSpark__9CEffect3D(struct Effect*s){int i,j;float g;int dec;
switch(s->sparkType){case 0:dec=4;g=0.005f;break;case 1:g=0.005f;dec=4;break;default:dec=4;g=0.005f;}
for(i=0;i<10;i++){struct Particle*p=s->spark[i];for(j=0;j<20;j++,p++){float*v=p->vel;if(p->alpha){p->pos[0]+=v[0]*10.0f;p->pos[1]+=v[1]*10.0f;p->pos[2]+=v[2]*10.0f;v[1]+=(rand()%10)*g;if(p->pos[1]>0.0f)v[1]=-v[1];sceVu0Normalize(v,v);p->alpha-=dec;}}}}
