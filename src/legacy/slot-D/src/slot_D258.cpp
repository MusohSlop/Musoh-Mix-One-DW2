struct Header246{char pad[28];int frames;};
struct MotionData246{Header246*data;};
struct Motion246{MotionData246*data;int first,end,current;int End(){return end;}void Current(int n){current=n;}void Assign(MotionData246*m){int last=m->data->frames-1;data=m;current=0;first=0;end=last;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: the motion
   0x100 (24 bytes), active 0x154, the second motion 0x190; the sprite manager's sprites at 0x8010 */
struct Actor246{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[167];Motion246 motion;char pad3[60];bool active;char pad4[56];Motion246 secondary;void Visible(bool b){visible=b;}void Enable(bool b){draw=b;active=b;}};
#else
struct Actor246{char pad0[86];unsigned char visible,pad1,draw;char pad2[143];Motion246 motion;char pad3[36];bool active;char pad4[32];Motion246 secondary;void Visible(bool b){visible=b;}void Enable(bool b){draw=b;active=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene246{void*unknown;Actor246*actors[7];};
#else
struct Scene246{int unknown;Actor246*actors[7];};
#endif
struct Sprite246{char pad[240];int id,pad2,enabled;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct Manager246{char pad[0x8010];Sprite246*sprite;};
#else
struct Manager246{char pad[0x400c];Sprite246*sprite;};
#endif
extern void *_10CBaseScene$m_pEffect3D;
extern Actor246 *_10CBaseScene$m_horseArray[4099];
extern char _10CBaseScene$m_clothArray[16396];
extern MotionData246 *_13CSceneManager$m_motionArray[515];
extern Manager246 *_13CSceneManager$m_pSpriteManager;
extern "C" void ClearSmoke__9CEffect3D(void*),SetSmokeAutoMove__9CEffect3DUc(void*,unsigned char);
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor246*,MotionData246*);
extern "C" int rand(void);
extern "C" void AttachHorse__9CHumanObjP9CHorseObj(Actor246*,Actor246*),SetSmokeObj__9CEffect3DP13CBaseModelObjUc(void*,Actor246*,unsigned char);
extern "C" void SetPosition__7CSpriteff(Sprite246*,float,float),SetSunDisp__9CEffect3Di(void*,int);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
struct Vec258{float x,y,z,w;} __attribute__((aligned(8)));
extern Vec258 _23CEulerGlobalInteraction$s_vecWorldWind;
extern bool _23CEulerGlobalInteraction$s_bUseWorldWind;
extern void *_10CBaseScene$m_pEffect2D,*_13CSceneManager$m_pLightManager,*_13CSceneManager$m_pCamera;
extern "C" void SetSmokeColor__9CEffect3DUcUcUc(void*,unsigned char,unsigned char,unsigned char);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(void*,unsigned char,unsigned char,int);
extern "C" void InitStage__2SRi7OP_TIME10OP_WEATHERfb(int,int,int,float,bool);
extern "C" void SetSize__7CSpriteff(Sprite246*,float,float),CreateSun__9CEffect3DPf(void*,float*);
extern "C" void SetObjectForLenzflare__9CEffect3DP13CBaseModelObjUc(void*,Actor246*,unsigned char);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(void*,void*,int,int,int);
extern "C" void SetupCut1__8CScene07(Scene246*s){
 ClearSmoke__9CEffect3D(_10CBaseScene$m_pEffect3D);SetSmokeAutoMove__9CEffect3DUc(_10CBaseScene$m_pEffect3D,1);
 SetSmokeColor__9CEffect3DUcUcUc(_10CBaseScene$m_pEffect3D,100,70,30);
 Actor246*h=_10CBaseScene$m_horseArray[0];h->Visible(true);h->Enable(true);
 SetMotion__13CBaseModelObjP11CMotionData(h,_13CSceneManager$m_motionArray[130]);
 h->secondary.Assign(_13CSceneManager$m_motionArray[131]);
 AttachHorse__9CHumanObjP9CHorseObj(s->actors[0],h);
 SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,h,1);
 SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,3,6,1);
 InitStage__2SRi7OP_TIME10OP_WEATHERfb(81,0,0,0.0f,false);
 Sprite246*spr=_13CSceneManager$m_pSpriteManager->sprite;
 SetSize__7CSpriteff(spr,640.0f,200.0f);SetPosition__7CSpriteff(spr,0.0f,-60.0f);
 spr->enabled=1;spr->id=21;
 Vec258 sun;sun.x=-7000.0f;sun.y=-1400.0f;sun.z=-850.0f;sun.w=1.0f;
 CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D,&sun.x);
 SetObjectForLenzflare__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,h,1);
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(10,_10CBaseScene$m_clothArray);
 Vec258 wind;wind.x=0.0f;wind.y=0.0f;wind.z=600.0f;wind.w=0.0f;
 _23CEulerGlobalInteraction$s_vecWorldWind=wind;_23CEulerGlobalInteraction$s_bUseWorldWind=true;
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,1,0,7);
}
