/* Draft imported from legacy dw2-worktrees/slot-D/src/slot_D301.cpp (wave 2, n5c). */
struct Vec299{float x,y,z,w;float X()const{return x;}float Y()const{return y;}float Z()const{return z;}void Set(float a,float b,float c){x=a;y=b;z=c;}};
struct View299{Vec299 dir[3],point[3],color[3],ambient,pad;int mode;char tail[60];};
struct Light299{float dir[3][4];Vec299 point[3];float color[3][4],ambient[4];void Direction(int i,float x,float y,float z){dir[0][i]=-x;dir[1][i]=-y;dir[2][i]=-z;}void Point(int i,float x,float y,float z){point[i].Set(x,y,z);}void Color(int i,float x,float y,float z){color[i][0]=x;color[i][1]=y;color[i][2]=z;}void Ambient(float x,float y,float z){ambient[0]=x;ambient[1]=y;ambient[2]=z;}};
extern View299 _16_GLOBAL_$N$g_pad$g_viewInfo;
extern Light299 *_13CSceneManager$m_pLightManager;
extern void *_16_GLOBAL_$N$g_pad$g_pScene;
extern "C" void SetParallelLight__13CSceneManager(void*),SetPointLight__13CSceneManager(void*);
extern "C" void ApplyLight__16_GLOBAL_$N$g_padv(){
 switch(_16_GLOBAL_$N$g_pad$g_viewInfo.mode){
 case 0:
  _13CSceneManager$m_pLightManager->Direction(0,_16_GLOBAL_$N$g_pad$g_viewInfo.dir[0].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.dir[0].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.dir[0].Z());
  _13CSceneManager$m_pLightManager->Direction(1,_16_GLOBAL_$N$g_pad$g_viewInfo.dir[1].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.dir[1].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.dir[1].Z());
  _13CSceneManager$m_pLightManager->Direction(2,_16_GLOBAL_$N$g_pad$g_viewInfo.dir[2].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.dir[2].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.dir[2].Z());
  SetParallelLight__13CSceneManager(_16_GLOBAL_$N$g_pad$g_pScene);break;
 case 1:
  _13CSceneManager$m_pLightManager->Point(0,_16_GLOBAL_$N$g_pad$g_viewInfo.point[0].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.point[0].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.point[0].Z());
  _13CSceneManager$m_pLightManager->Point(1,_16_GLOBAL_$N$g_pad$g_viewInfo.point[1].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.point[1].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.point[1].Z());
  _13CSceneManager$m_pLightManager->Point(2,_16_GLOBAL_$N$g_pad$g_viewInfo.point[2].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.point[2].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.point[2].Z());
  SetPointLight__13CSceneManager(_16_GLOBAL_$N$g_pad$g_pScene);break;
 case 2:SetParallelLight__13CSceneManager(_16_GLOBAL_$N$g_pad$g_pScene);break;
 }
 if(_16_GLOBAL_$N$g_pad$g_viewInfo.mode!=2){
  _13CSceneManager$m_pLightManager->Color(0,_16_GLOBAL_$N$g_pad$g_viewInfo.color[0].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.color[0].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.color[0].Z());
  _13CSceneManager$m_pLightManager->Color(1,_16_GLOBAL_$N$g_pad$g_viewInfo.color[1].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.color[1].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.color[1].Z());
  _13CSceneManager$m_pLightManager->Color(2,_16_GLOBAL_$N$g_pad$g_viewInfo.color[2].X(),_16_GLOBAL_$N$g_pad$g_viewInfo.color[2].Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.color[2].Z());
  _13CSceneManager$m_pLightManager->Ambient(_16_GLOBAL_$N$g_pad$g_viewInfo.ambient.X(),_16_GLOBAL_$N$g_pad$g_viewInfo.ambient.Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.ambient.Z());
 }else{
  _13CSceneManager$m_pLightManager->Color(0,0,0,0);_13CSceneManager$m_pLightManager->Color(1,0,0,0);_13CSceneManager$m_pLightManager->Color(2,0,0,0);
  _13CSceneManager$m_pLightManager->Ambient(_16_GLOBAL_$N$g_pad$g_viewInfo.ambient.X(),_16_GLOBAL_$N$g_pad$g_viewInfo.ambient.Y(),_16_GLOBAL_$N$g_pad$g_viewInfo.ambient.Z());
 }
}
