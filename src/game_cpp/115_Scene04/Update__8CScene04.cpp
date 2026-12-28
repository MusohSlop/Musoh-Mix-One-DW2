#include "region.h"
#if DW2_PAL
#define S04_TICK(t) ((t)*5/6)              /* EU (50 Hz): sll/addu (x5), div by 6 */
#else
#define S04_TICK(t) (t)
#endif
struct Obj282{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];virtual ~Obj282();virtual void Update();};
struct Motion282{void*data;int first,end,current;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj) at its x86-64 offsets: the motion 0x100, the matrices 0x130, current 0x150
   (as legacy slot_D284, which US and JP link; EU, FR and DE link this unit, and read the motion's end from the
   PS2 offset: their attract opening's scene 4 ended two ticks after it began) */
struct Actor282{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[167];Motion282 motion;char pad3[24];char*matrices[2];char pad4[16];int selected;bool active;void Visible(bool b){visible=b;}void Active(bool b){active=b;}void Draw(bool b){draw=b;}void Enable(bool b){draw=b;active=b;}};
#else
struct Actor282{char pad0[86];unsigned char visible,pad1,draw;char pad2[143];Motion282 motion;char pad3[16];char*matrices[2];char pad4[8];int selected;bool active;void Visible(bool b){visible=b;}void Active(bool b){active=b;}void Draw(bool b){draw=b;}void Enable(bool b){draw=b;active=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene282{void*unknown;Actor282*first,*actor;int id;};
#else
struct Scene282{int unknown;Actor282*first,*actor;int id;};
#endif
extern Obj282 *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pLocus,*_10CBaseScene$m_pEffect2D;
extern Actor282 *_10CBaseScene$m_soldierArray[4099];
extern int _13CSceneManager$m_nCurrentTick,S04_SOLDIER_NUM,hit_count282,hit_frames282[2][9],hit_soldiers282[2][9];
extern void *_13CSceneManager$m_motionArray[515];
extern "C" int Update__10CBaseScene(Scene282*);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene282*,void*,int);
extern "C" float*__opRA3_A3_f__7CMatrix(void*);
extern "C" void sceVu0CopyMatrix(float*,float*),sceVu0CopyVector(float*,float*);
extern "C" void SetPlane__9CEffect3DPfiP13CBaseModelObj(Obj282*,float*,int,void*),SetSpark__9CEffect3DPf(Obj282*,float*);
extern "C" int Update__8CScene04(Scene282*s){
 if(_13CSceneManager$m_nCurrentTick==1){
  s->actor->Active(false);
  for(int i=0;i<S04_SOLDIER_NUM;i++){
   {Actor282*a=_10CBaseScene$m_soldierArray[i];a->Active(i<S04_SOLDIER_NUM/2-1||(s->id==13?i==S04_SOLDIER_NUM/2+1:i==S04_SOLDIER_NUM/2));}
   {Actor282*a=_10CBaseScene$m_soldierArray[i];a->Draw(i<S04_SOLDIER_NUM/2-1||(s->id==13?i==S04_SOLDIER_NUM/2+1:i==S04_SOLDIER_NUM/2));}
  }
 }
 if(_13CSceneManager$m_nCurrentTick==S04_TICK(153)){
  s->actor->Visible(true);s->actor->Enable(true);s->actor->motion.current=_13CSceneManager$m_nCurrentTick;
  for(int i=0;i<S04_SOLDIER_NUM;i++){
   {Actor282*a=_10CBaseScene$m_soldierArray[i];a->Visible(i>=S04_SOLDIER_NUM/2-1&&(s->id==13?i!=S04_SOLDIER_NUM/2+1:i!=S04_SOLDIER_NUM/2));}
   {Actor282*a=_10CBaseScene$m_soldierArray[i];a->Active(i>=S04_SOLDIER_NUM/2-1&&(s->id==13?i!=S04_SOLDIER_NUM/2+1:i!=S04_SOLDIER_NUM/2));}
   {Actor282*a=_10CBaseScene$m_soldierArray[i];a->Draw(false);}
   if(i>=S04_SOLDIER_NUM/2-1&&(s->id==13?i!=S04_SOLDIER_NUM/2+1:i!=S04_SOLDIER_NUM/2))_10CBaseScene$m_soldierArray[i]->motion.current=_13CSceneManager$m_nCurrentTick;
  }
 }
 Update__10CBaseScene(s);
 SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[77],_13CSceneManager$m_nCurrentTick);
 int pattern=s->id!=13;
 if(_13CSceneManager$m_nCurrentTick==S04_TICK(hit_frames282[pattern][hit_count282])){
  float mat[16],pos[4];Actor282*a=_10CBaseScene$m_soldierArray[hit_soldiers282[pattern][hit_count282]];
  sceVu0CopyMatrix(mat,__opRA3_A3_f__7CMatrix(a->matrices[a->selected]+512));sceVu0CopyVector(pos,&mat[12]);
  SetSpark__9CEffect3DPf(_10CBaseScene$m_pEffect3D,pos);SetPlane__9CEffect3DPfiP13CBaseModelObj(_10CBaseScene$m_pEffect3D,pos,2,0);
  SetPlane__9CEffect3DPfiP13CBaseModelObj(_10CBaseScene$m_pEffect3D,pos,1,_10CBaseScene$m_soldierArray[hit_soldiers282[pattern][hit_count282]]);hit_count282++;
 }
 _10CBaseScene$m_pEffect3D->Update();_10CBaseScene$m_pLocus->Update();_10CBaseScene$m_pEffect2D->Update();
 Motion282*m=&s->actor->motion;_13CSceneManager$m_nCurrentTick++;return m->current!=m->end;
}
