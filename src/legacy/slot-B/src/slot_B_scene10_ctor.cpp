inline void* operator new(unsigned int,void*p){return p;}
class CEffect3D;class CEffect2D;class CLocus;class CMotionData;
extern "C" {
extern void* __13CSceneManager(void*);
extern unsigned _vt$8CScene07[],_vt$8CScene08[],_vt$8CScene09[],_vt$8CScene10[];
extern CEffect3D*_10CBaseScene$m_pEffect3D;extern CEffect2D*_10CBaseScene$m_pEffect2D;extern CLocus*_10CBaseScene$m_pLocus;extern CMotionData*_10CBaseScene$m_pCameraMotion,*_10CBaseScene$m_pLightMotion;extern void*_10CBaseScene$m_pData;
struct Scene {void*vtable;void*actors[3];int field;Scene();};
struct Scene07 {void*vtable;void*actors[7];void*other[16];char pad[16];int field;};
struct Scene08 {void*vtable;void*actors[3];void*other[12];int field;};


}
inline Scene::Scene(){Scene*s=this;int i;__13CSceneManager(s);_10CBaseScene$m_pEffect3D=0;_10CBaseScene$m_pEffect2D=0;s->vtable=_vt$8CScene09;_10CBaseScene$m_pLocus=0;_10CBaseScene$m_pCameraMotion=0;_10CBaseScene$m_pLightMotion=0;_10CBaseScene$m_pData=0;for(i=2;i>=0;i--)s->actors[i]=0;}
extern "C" {
struct Scene*__8CScene10(struct Scene*s){new(s)Scene;s->vtable=_vt$8CScene10;s->field=0;return s;}
}
