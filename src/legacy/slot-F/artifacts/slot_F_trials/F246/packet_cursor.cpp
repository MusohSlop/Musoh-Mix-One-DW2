#pragma interface
typedef unsigned int u32;
class CTextureManager;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:char prefix[86];unsigned char visible;char padding[5];virtual~CBaseObj();virtual void Update();virtual u32*AddChunkNormalPacket(u32*,CTextureManager*);};
#else
class CBaseObj{public:char prefix[86];unsigned char visible;char padding[5];virtual~CBaseObj();virtual void Update();virtual u32*AddChunkNormalPacket(u32*,CTextureManager*);};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CModelObj:public CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:char model[0x80];void*dw2_pe0;char dw2_e4[4];void*dw2_pe8;char dw2_ec[12];void*dw2_pf8;char dw2_fc[12];void*dw2_p108[4];char dw2_118[12];char dw2_a124[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_124[12];void*dw2_p130[2];char dw2_138[8];u32*AddChunkNormalPacket(u32*,CTextureManager*);void AddVisible(u32*&packet,CTextureManager*textures){if(visible)packet=CModelObj::AddChunkNormalPacket(packet,textures);}};
#else
class CModelObj:public CBaseObj{public:char model[224];u32*AddChunkNormalPacket(u32*,CTextureManager*);void AddVisible(u32*&packet,CTextureManager*textures){if(visible)packet=CModelObj::AddChunkNormalPacket(packet,textures);}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CLightModelObj:public CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:char model[0x80];void*dw2_pe0;char dw2_e4[4];void*dw2_pe8;char dw2_ec[12];void*dw2_pf8;char dw2_fc[12];void*dw2_p108[4];char dw2_118[12];char dw2_a124[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_124[12];void*dw2_p130[2];char dw2_138[8];u32*AddChunkNormalPacket(u32*,CTextureManager*);};
#else
class CLightModelObj:public CBaseObj{public:char model[224];u32*AddChunkNormalPacket(u32*,CTextureManager*);};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CHumanObj:public CLightModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_a140[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); public:void*dw2_p140;char secondary[12];CModelObj weapons[2];int unknown;CBaseObj*attachments[4];int count;u32*AddChunkNormalPacket(u32*,CTextureManager*);};
#else
class CHumanObj:public CLightModelObj{public:char secondary[16];CModelObj weapons[2];int unknown;CBaseObj*attachments[4];int count;u32*AddChunkNormalPacket(u32*,CTextureManager*);};
#endif
u32*CHumanObj::AddChunkNormalPacket(u32*packet,CTextureManager*textures){
 weapons[0].AddVisible(packet,textures);
 weapons[1].AddVisible(packet,textures);
 if(visible){
  packet=CLightModelObj::AddChunkNormalPacket(packet,textures);
  for(int i=0;i<count;i++)packet=attachments[i]->AddChunkNormalPacket(packet,textures);
 }
 return packet;
}
