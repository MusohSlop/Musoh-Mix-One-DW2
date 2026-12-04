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
extern char _10CBaseScene$m_clothArray[16396];
extern int _13CSceneManager$m_nCurrentTick,hit_count243,hit_frames243[6];
extern "C" int Update__10CBaseScene(Scene243*);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene243*,void*,int);
extern "C" void Scene05ResetCloth__FRCQ22CUt9CPtrArray2Z9CClothObji4096(void*);
extern "C" int Update__8CScene05(Scene243*s){
 if(_13CSceneManager$m_nCurrentTick==50)Scene05ResetCloth__FRCQ22CUt9CPtrArray2Z9CClothObji4096(_10CBaseScene$m_clothArray);
 Update__10CBaseScene(s);
 SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_10CBaseScene$m_pCameraMotion,_13CSceneManager$m_nCurrentTick);
 if(_13CSceneManager$m_nCurrentTick==hit_frames243[hit_count243])hit_count243++;
 _10CBaseScene$m_pEffect3D->Update();_10CBaseScene$m_pEffect2D->Update();
 Motion243*m=&s->actor->motion;_13CSceneManager$m_nCurrentTick++;return m->end!=m->current;
}
