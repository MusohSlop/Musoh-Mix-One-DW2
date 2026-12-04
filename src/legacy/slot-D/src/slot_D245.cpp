struct Obj245{char pad[92];virtual ~Obj245();virtual void Update();};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene245{void*unknown;};
#else
struct Scene245{int unknown;};
#endif
struct Sprite245;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the sprite manager's first sprite pointer at 0x8010 (4096 pointers before it: tools/pc_port/m64_views.py) */
struct Manager245{char pad[0x8010];Sprite245*sprite;};
#else
struct Manager245{char pad[0x400c];Sprite245*sprite;};
#endif
struct Frame245{char pad[28];int end;};
struct Camera245{Frame245*data;};
extern Obj245 *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pEffect2D,*_10CBaseScene$m_pLocus;
extern Obj245 *_10CBaseScene$m_clothArray[4099];
extern Camera245 *_10CBaseScene$m_pCameraMotion;
extern Manager245 *_13CSceneManager$m_pSpriteManager;
extern int _13CSceneManager$m_nCurrentTick,_nTigerScaleNum;
extern unsigned _vFadeColor;
extern "C" int Update__10CBaseScene(Scene245*);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene245*,void*,int);
extern "C" void SetScale__7CSpriteff(Sprite245*,float,float),AddPosition__7CSpriteff(Sprite245*,float,float);
extern "C" void ResetLocus__6CLocusi(Obj245*,int),SetScaleNum__9CEffect2Di(Obj245*,int);
extern "C" int Update__8CScene06(Scene245*s){
 Update__10CBaseScene(s);
 SetCameraMotion__13CSceneManagerP11CMotionDatai(s,_10CBaseScene$m_pCameraMotion,_13CSceneManager$m_nCurrentTick);
 Sprite245*sprite=_13CSceneManager$m_pSpriteManager->sprite;
 SetScale__7CSpriteff(sprite,1.001f,1.001f);AddPosition__7CSpriteff(sprite,-0.1f,0.1f);
 if(_13CSceneManager$m_nCurrentTick==0)ResetLocus__6CLocusi(_10CBaseScene$m_pLocus,0);
 else _10CBaseScene$m_pLocus->Update();
 _10CBaseScene$m_pEffect3D->Update();
 if(_13CSceneManager$m_nCurrentTick%15==0)_nTigerScaleNum++;
 SetScaleNum__9CEffect2Di(_10CBaseScene$m_pEffect2D,_nTigerScaleNum);
 _10CBaseScene$m_pEffect2D->Update();
 if(_13CSceneManager$m_nCurrentTick>=31&&((unsigned char*)&_vFadeColor)[3])((unsigned char*)&_vFadeColor)[3]--;
 _10CBaseScene$m_clothArray[0]->Update();
 _13CSceneManager$m_nCurrentTick++;
 return _10CBaseScene$m_pCameraMotion->data->end!=_13CSceneManager$m_nCurrentTick;
}
