#pragma interface
typedef unsigned int u32;
class CTextureManager;
class CBaseObj{public:char prefix[92];virtual~CBaseObj();virtual void Update();virtual u32*AddChunkNormalPacket(u32*,CTextureManager*);virtual u32*AddChunkAlphaPacket(u32*,CTextureManager*);};
class CLightManager{public:char prefix[160];int mode;};
class CSpriteManager{public:u32*RenderBack(u32*,CTextureManager*);u32*RenderFront(u32*,CTextureManager*);};
struct Objects{CBaseObj*items[512];int count;CBaseObj**begin,**end;CBaseObj*operator[](int i){return items[i];}int Count(){return count;}};
extern "C" u32 ParallelEngine[],PointEngine[];
class CSceneManager{public:static CLightManager*m_pLightManager;static CSpriteManager*m_pSpriteManager;static CTextureManager*m_pTexManager;static Objects m_objArray;u32*RenderSceneSetup(u32*);u32*RenderScene(u32*);};
static inline void AddCall(u32*&packet,u32*engine){packet[0]=0x50000000;packet[1]=(u32)engine;packet+=2;}
u32*CSceneManager::RenderScene(u32*packet){
 packet=RenderSceneSetup(packet);
 if(!m_pLightManager->mode)AddCall(packet,ParallelEngine);else AddCall(packet,PointEngine);
 *packet++=0;*packet++=0;
 packet[0]=0x10000000;packet[1]=0;packet+=2;*packet++=0x14000000;*packet++=0;
 packet=m_pSpriteManager->RenderBack(packet,m_pTexManager);
 for(int i=0;i<m_objArray.Count();i++)packet=m_objArray[i]->AddChunkNormalPacket(packet,m_pTexManager);
 for(int i=0;i<m_objArray.Count();i++)packet=m_objArray[i]->AddChunkAlphaPacket(packet,m_pTexManager);
 return m_pSpriteManager->RenderFront(packet,m_pTexManager);
}
