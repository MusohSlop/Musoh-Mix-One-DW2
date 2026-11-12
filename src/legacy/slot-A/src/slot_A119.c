extern void* __13CSceneManager(void*);
extern unsigned _vt$8CScene07[],_vt$8CScene08[],_vt$8CScene09[],_vt$8CScene10[];
extern void *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pEffect2D,*_10CBaseScene$m_pLocus,*_10CBaseScene$m_pCameraMotion,*_10CBaseScene$m_pLightMotion,*_10CBaseScene$m_pData;
struct Scene {void*vtable;void*actors[3];int field;};
struct Scene07 {void*vtable;void*actors[7];void*other[16];char pad[16];int field;};
struct Scene08 {void*vtable;void*actors[3];void*other[12];int field;};

static inline void Scene9(struct Scene*s){int i;__13CSceneManager(s);_10CBaseScene$m_pEffect3D=0;_10CBaseScene$m_pEffect2D=0;s->vtable=_vt$8CScene09;_10CBaseScene$m_pLocus=0;_10CBaseScene$m_pCameraMotion=0;_10CBaseScene$m_pLightMotion=0;_10CBaseScene$m_pData=0;for(i=2;i>=0;i--)s->actors[i]=0;}
struct Scene*__8CScene09(struct Scene*s){Scene9(s);return s;}
struct Scene07*__8CScene07(struct Scene07*s){int i;__13CSceneManager(s);_10CBaseScene$m_pEffect3D=0;_10CBaseScene$m_pEffect2D=0;s->vtable=_vt$8CScene07;_10CBaseScene$m_pLocus=0;_10CBaseScene$m_pCameraMotion=0;_10CBaseScene$m_pLightMotion=0;_10CBaseScene$m_pData=0;s->field=0;for(i=6;i>=0;i--)s->actors[i]=0;for(i=15;i>=0;i--)s->other[i]=0;return s;}
struct Scene08*__8CScene08(struct Scene08*s){int i;__13CSceneManager(s);_10CBaseScene$m_pEffect3D=0;_10CBaseScene$m_pEffect2D=0;s->vtable=_vt$8CScene08;_10CBaseScene$m_pLocus=0;_10CBaseScene$m_pCameraMotion=0;_10CBaseScene$m_pLightMotion=0;_10CBaseScene$m_pData=0;for(i=2;i>=0;i--)s->actors[i]=0;for(i=11;i>=0;i--)s->other[i]=0;s->field=0;return s;}
