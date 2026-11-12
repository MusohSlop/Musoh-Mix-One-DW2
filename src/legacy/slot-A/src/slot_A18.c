typedef unsigned char u8;
extern void __13CSceneManager(void *);
extern void *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pEffect2D,*_10CBaseScene$m_pLocus,*_10CBaseScene$m_pCameraMotion,*_10CBaseScene$m_pLightMotion,*_10CBaseScene$m_pData;
#define RESET_BASE _10CBaseScene$m_pEffect3D=0;_10CBaseScene$m_pEffect2D=0;_10CBaseScene$m_pLocus=0;_10CBaseScene$m_pCameraMotion=0;_10CBaseScene$m_pLightMotion=0;_10CBaseScene$m_pData=0;
#define CONSTRUCTOR(name,table,extra) extern u8 table[]; void *name(void *self){__13CSceneManager(self);*(void**)self=table;extra RESET_BASE return self;}
CONSTRUCTOR(__10CBaseScene,_vt$10CBaseScene,)
CONSTRUCTOR(__8CScene00,_vt$8CScene00,((int*)self)[1]=0;)
CONSTRUCTOR(__8CScene01,_vt$8CScene01,((int*)self)[1]=0;)
CONSTRUCTOR(__8CScene02,_vt$8CScene02,((int*)self)[1]=0;((int*)self)[2]=0;)
CONSTRUCTOR(__8CScene03,_vt$8CScene03,((int*)self)[1]=0;((int*)self)[7]=0;((int*)self)[8]=0;)
CONSTRUCTOR(__8CScene04,_vt$8CScene04,((int*)self)[1]=0;((int*)self)[2]=0;)
CONSTRUCTOR(__8CScene05,_vt$8CScene05,((int*)self)[1]=0;)
CONSTRUCTOR(__8CScene06,_vt$8CScene06,((int*)self)[1]=0;)
