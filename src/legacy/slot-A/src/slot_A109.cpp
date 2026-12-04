typedef unsigned char u8;
extern "C" void Unit__7CMatrix(void*),ClearParticle__9CEffect3D(void*);
extern "C" unsigned _vt$8CBaseObj[],_vt$9CEffect3D[];
inline void *operator new(unsigned int,void*p){return p;}
inline void *operator new[](unsigned int,void*p){return p;}
struct Matrix {float data[4][4] __attribute__((aligned(16)));Matrix(){Unit__7CMatrix(this);}};
struct Vector {float data[4];Vector(float x,float y,float z){data[0]=x;data[1]=y;data[2]=z;data[3]=1;}};
extern "C" void Unit__7CVector(void*);
struct Vec {float data[4];Vec(){Unit__7CVector(this);}};
struct Particle {Vec pos,vel;char fields[16];};
struct Group {Particle particles[20];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CEffect3D's particle arrays at their x86-64 offsets (0x80, 0x2610, 0x8020, 0xcc80, the sun 0xd040,
   the indelible ones 0xd100: tools/pc_port/m64_views.py); the pads cover the smoke objects', planes' and lens pointers */
struct Effect {Matrix transform;Vector pos;float scale;short id;u8 active,visible,flag,padding[3];void*vtable;char pad0[24];Group first[10];char pad1[16];Particle second[400];char pad2[3856];Group third[20];char pad3[352];Particle fourth[20];Particle sun;char pad4[144];Particle fifth[20];};
#else
struct Effect {Matrix transform;Vector pos;float scale;short id;u8 active,visible,flag,padding[3];void*vtable;char pad0[16];Group first[10];char pad1[16];Particle second[400];char pad2[3216];Group third[20];char pad3[176];Particle fourth[20];Particle sun;char pad4[96];Particle fifth[20];};
#endif
extern "C" Effect*__9CEffect3Di(Effect*s,int id){s->vtable=_vt$8CBaseObj;new(&s->transform)Matrix;new(&s->pos)Vector(0,0,0);s->scale=1;s->id=id;s->active=1;s->visible=1;s->flag=0;s->vtable=_vt$9CEffect3D;new(s->first)Group[10];new(s->second)Particle[400];new(s->third)Group[20];new(s->fourth)Particle[20];new(&s->sun)Particle;new(s->fifth)Particle[20];ClearParticle__9CEffect3D(s);return s;}
