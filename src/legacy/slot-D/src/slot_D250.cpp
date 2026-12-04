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
struct Sprite246;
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
extern "C" void SetupCut2__8CScene07(Scene246*s){
 ClearSmoke__9CEffect3D(_10CBaseScene$m_pEffect3D);SetSmokeAutoMove__9CEffect3DUc(_10CBaseScene$m_pEffect3D,1);
 for(int i=0;i<3;i++){
  s->actors[i]->Visible(true);s->actors[i]->Enable(true);
  Actor246*h=_10CBaseScene$m_horseArray[i];Motion246*m=&h->motion;h->Visible(true);h->Enable(true);
  SetMotion__13CBaseModelObjP11CMotionData(h,_13CSceneManager$m_motionArray[130]);
  h->secondary.Assign(_13CSceneManager$m_motionArray[132+i]);
  m->Current(rand()%(m->End()+1));
  AttachHorse__9CHumanObjP9CHorseObj(s->actors[i],h);
  SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,h,1);
 }
 SetPosition__7CSpriteff(_13CSceneManager$m_pSpriteManager->sprite,0.0f,-30.0f);
 SetSunDisp__9CEffect3Di(_10CBaseScene$m_pEffect3D,0);
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(11,_10CBaseScene$m_clothArray);
}
