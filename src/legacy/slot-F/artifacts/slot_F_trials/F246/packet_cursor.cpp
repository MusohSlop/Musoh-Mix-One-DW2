#pragma interface
typedef unsigned int u32;
class CTextureManager;
class CBaseObj{public:char prefix[86];unsigned char visible;char padding[5];virtual~CBaseObj();virtual void Update();virtual u32*AddChunkNormalPacket(u32*,CTextureManager*);};
class CModelObj:public CBaseObj{public:char model[224];u32*AddChunkNormalPacket(u32*,CTextureManager*);void AddVisible(u32*&packet,CTextureManager*textures){if(visible)packet=CModelObj::AddChunkNormalPacket(packet,textures);}};
class CLightModelObj:public CBaseObj{public:char model[224];u32*AddChunkNormalPacket(u32*,CTextureManager*);};
class CHumanObj:public CLightModelObj{public:char secondary[16];CModelObj weapons[2];int unknown;CBaseObj*attachments[4];int count;u32*AddChunkNormalPacket(u32*,CTextureManager*);};
u32*CHumanObj::AddChunkNormalPacket(u32*packet,CTextureManager*textures){
 weapons[0].AddVisible(packet,textures);
 weapons[1].AddVisible(packet,textures);
 if(visible){
  packet=CLightModelObj::AddChunkNormalPacket(packet,textures);
  for(int i=0;i<count;i++)packet=attachments[i]->AddChunkNormalPacket(packet,textures);
 }
 return packet;
}
