#include "region.h"
#if DW2_PAL
#define S02_TICK(t) ((t)*5/6)              /* EU (50 Hz): sll/addu (x5), div by 6 */
#else
#define S02_TICK(t) (t)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Motion243{void*pad0;int pad1,current,end;};
struct Obj243{char dw2_a0[0] __attribute__((aligned(16)));char pad[92];virtual ~Obj243();virtual void Update();};
struct Actor243:Obj243{char pad2[144];Motion243 motion;};
#else
struct Motion243{int pad[2],current,end;};
struct Obj243{char pad[92];virtual ~Obj243();virtual void Update();};
struct Actor243:Obj243{char pad2[136];Motion243 motion;};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene243{void*unknown;Actor243*actor;};
#else
struct Scene243{int unknown;Actor243*actor;};
#endif
extern Obj243 *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pEffect2D;
extern void *_10CBaseScene$m_pCameraMotion;
extern void *_13CSceneManager$m_motionArray[515];
extern Obj243 *_10CBaseScene$m_pLocus;
extern int _13CSceneManager$m_nCurrentTick,hit_count244,pair244,hit_frames244[9][9];
extern "C" int Update__10CBaseScene(Scene243*);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene243*,void*,int);
extern "C" void GetWeaponPosition__6CLocusiPf(Obj243*,int,float*);
extern "C" void SetSpark__9CEffect3DPf(Obj243*,float*);
extern "C" void SetPlane__9CEffect3DPfiP13CBaseModelObj(Obj243*,float*,int,void*);
extern "C" int Update__8CScene02(Scene243*s){
 float point[4];
 Update__10CBaseScene(s);
 SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[34],_13CSceneManager$m_nCurrentTick);
 if(_13CSceneManager$m_nCurrentTick==S02_TICK(hit_frames244[pair244][hit_count244])){
  GetWeaponPosition__6CLocusiPf(_10CBaseScene$m_pLocus,0,point);
  SetSpark__9CEffect3DPf(_10CBaseScene$m_pEffect3D,point);
  SetPlane__9CEffect3DPfiP13CBaseModelObj(_10CBaseScene$m_pEffect3D,point,0,0);
  hit_count244++;
 }
 _10CBaseScene$m_pEffect3D->Update();_10CBaseScene$m_pLocus->Update();_10CBaseScene$m_pEffect2D->Update();
 Motion243*m=&s->actor->motion;_13CSceneManager$m_nCurrentTick++;return m->end!=m->current;
}
