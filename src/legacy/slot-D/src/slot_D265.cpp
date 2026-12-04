struct Obj259{char pad[92];virtual ~Obj259();virtual void Update();};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor's matrices at 0x130, its current buffer at 0x150; the scene's vtable pointer and three
   actors 32 bytes */
struct Actor259{char pad[0x130];char*matrices[2];char pad2[16];int selected;};
struct Scene259{char pad[32];Actor259*actors[12];int cut;int ticks[6];};
#else
struct Actor259{char pad[264];char*matrices[2];char pad2[8];int selected;};
struct Scene259{char pad[16];Actor259*actors[12];int cut;int ticks[6];};
#endif
extern Obj259 *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pLocus;
extern int _13CSceneManager$m_nCurrentTick,hit_count259;
extern int *_pnHitArray[6];
extern void *_13CSceneManager$m_motionArray[515];
extern "C" int Update__10CBaseScene(Scene259*);
extern "C" void SetupCut2__8CScene08(Scene259*),SetupCut3__8CScene08(Scene259*),SetupCut4__8CScene08(Scene259*),SetupCut5__8CScene08(Scene259*),SetupCut6__8CScene08(Scene259*);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene259*,void*,int);
extern "C" float*__opRA3_A3_f__7CMatrix(void*);
extern "C" void sceVu0CopyMatrix(float*,float*),sceVu0CopyVector(float*,float*);
extern "C" void SetPlane__9CEffect3DPfiP13CBaseModelObj(Obj259*,float*,int,void*);
extern "C" int Update__8CScene08(Scene259*s){
 if(_13CSceneManager$m_nCurrentTick==s->ticks[s->cut]){
  switch(s->cut++){
   case 0:SetupCut2__8CScene08(s);hit_count259=0;break;
   case 1:SetupCut3__8CScene08(s);hit_count259=0;break;
   case 2:SetupCut4__8CScene08(s);hit_count259=0;break;
   case 3:SetupCut5__8CScene08(s);hit_count259=0;break;
   case 4:SetupCut6__8CScene08(s);hit_count259=0;break;
  }
  _13CSceneManager$m_nCurrentTick=0;
 }
 Update__10CBaseScene(s);
 switch(s->cut){
  case 0:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[199],_13CSceneManager$m_nCurrentTick);break;
  case 1:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[207],_13CSceneManager$m_nCurrentTick);break;
  case 2:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[215],_13CSceneManager$m_nCurrentTick);break;
  case 3:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[217],_13CSceneManager$m_nCurrentTick);break;
  case 4:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[219],_13CSceneManager$m_nCurrentTick);break;
  case 5:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_13CSceneManager$m_motionArray[222],_13CSceneManager$m_nCurrentTick);break;
 }
 if(s->cut<3&&_13CSceneManager$m_nCurrentTick==_pnHitArray[s->cut][hit_count259]){
  float mat[16],pos[4];Actor259*a=s->actors[_pnHitArray[s->cut+3][hit_count259]];
  sceVu0CopyMatrix(mat,__opRA3_A3_f__7CMatrix(a->matrices[a->selected]+512));
  sceVu0CopyVector(pos,&mat[12]);SetPlane__9CEffect3DPfiP13CBaseModelObj(_10CBaseScene$m_pEffect3D,pos,3,0);hit_count259++;
 }
 _10CBaseScene$m_pEffect3D->Update();_10CBaseScene$m_pLocus->Update();_13CSceneManager$m_nCurrentTick++;
 if(s->cut==5&&_13CSceneManager$m_nCurrentTick==s->ticks[5])return 0;return 1;
}
