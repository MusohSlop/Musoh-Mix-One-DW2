typedef unsigned char u8;
struct Particle {float pos[4],vel[4],size,rot;u8 alpha;char pad[7];void Clear(){alpha=0;size=0;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CEffect3D at its x86-64 offsets (tools/pc_port/m64_views.py): the smoke objects 96 bytes from 0x7110
   (their model pointer first), the lens objects' pointers at 0xd078, the indelible particles from 0xd100 */
struct Other {void *active;char pad[88];void Clear(){active=0;}};
struct Effect {char base[112];int active;char pad0[12];struct Particle first[10][20];u8 mode;char pad1[3];int count,index;u8 flag;char pad2[3];struct Particle second[400];struct Other other[40];u8 r,g,b,a;int field;char pad3[8];struct Particle third[20][20];int fourthcount;char pad5[348];struct Particle fourth[20];struct Particle sun;int sunactive,suntimer;void *counts[10];char pad6[16];int fifthcount;u8 flags[20];char pad7[16];struct Particle fifth[20];};
#else
struct Other {int active;char pad[76];void Clear(){active=0;}};
struct Effect {char base[96];int active;char pad0[12];struct Particle first[10][20];u8 mode;char pad1[3];int count,index;u8 flag;char pad2[3];struct Particle second[400];struct Other other[40];u8 r,g,b,a;int field;char pad3[8];struct Particle third[20][20];int fourthcount;char pad5[172];struct Particle fourth[20];struct Particle sun;int sunactive,suntimer,counts[10];char pad6[16];int fifthcount;u8 flags[20];char pad7[8];struct Particle fifth[20];};
#endif
extern "C" void ClearParticle__9CEffect3D(struct Effect*s){int i,j;for(i=0;i<400;i++){s->second[i].Clear();}for(i=0;i<40;i++)s->other[i].Clear();for(i=0;i<10;i++){Particle*p=s->first[i];for(j=0;j<20;j++,p++)p->Clear();}for(i=0;i<20;i++){Particle*p=s->third[i];for(j=0;j<20;j++,p++)p->Clear();}for(i=0;i<20;i++){s->fourth[i].Clear();}for(i=0;i<20;i++){s->fifth[i].Clear();}s->active=0;s->mode=0;s->count=0;s->index=0;s->flag=0;s->r=s->g=s->b=s->a=128;s->field=0;s->fourthcount=0;for(i=9;i>=0;i--)s->counts[i]=0;s->sunactive=0;s->suntimer=0;s->fifthcount=0;}
