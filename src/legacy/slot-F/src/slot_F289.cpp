#pragma interface
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CTextureManager {
public:
 char pad[0]; void *dw2_p0[4096]; char dw2_pad_4000[4]; void *dw2_p4004[4098]; char dw2_pad_800c[4]; void *dw2_p8010[2]; char dw2_pad_8018[4];
 short bankA,bankB,start,mid,endPalette,endTexture;
 virtual ~CTextureManager();
 virtual int Init(int,int);
 virtual void Clear();
};
#else
class CTextureManager {
public:
 char pad[0x801c];
 short bankA,bankB,start,mid,endPalette,endTexture;
 virtual ~CTextureManager();
 virtual int Init(int,int);
 virtual void Clear();
};
#endif
int CTextureManager::Init(int begin,int end){Clear();int top=begin+8;start=begin;endPalette=end-8;endTexture=end-4;mid=begin+(end-top)/2;bankA=1;bankB=1;return 1;}
