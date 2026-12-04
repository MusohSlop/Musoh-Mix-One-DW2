typedef unsigned char u8;
extern void sceVu0CopyVector(void*,const void*);
struct Particle {float pos[4],vel[4],size,rot;u8 alpha;char pad[7];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect {char pad[53312];struct Particle sun;int sunactive,suntimer;void *counts[10];char pad2[10];u8 sunr,sung,sunb,suna;char pad3[2];int indeliblecount;u8 flags[20];char pad4[16];struct Particle indelible[20];};
#else
struct Effect {char pad[52480];struct Particle sun;int sunactive,suntimer,counts[10];char pad2[10];u8 sunr,sung,sunb,suna;char pad3[2];int indeliblecount;u8 flags[20];char pad4[8];struct Particle indelible[20];};
#endif
void CreateSun__9CEffect3DPf(struct Effect*s,float*p){sceVu0CopyVector(s->sun.pos,p);s->sun.size=20.0f;s->sunr=128;s->sung=96;s->sunb=0;s->suntimer=0;s->suna=64;s->sunactive=1;}
void UpdateIndelible__9CEffect3D(struct Effect*s){int i;struct Particle*p=s->indelible;for(i=0;i<s->indeliblecount;i++,p++){if(!s->flags[i]){if(p->alpha<31)p->alpha++;else p->alpha=0;}}}
