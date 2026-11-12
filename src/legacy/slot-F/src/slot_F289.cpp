#pragma interface
class CTextureManager {
public:
 char pad[0x801c];
 short bankA,bankB,start,mid,endPalette,endTexture;
 virtual ~CTextureManager();
 virtual int Init(int,int);
 virtual void Clear();
};
int CTextureManager::Init(int begin,int end){Clear();int top=begin+8;start=begin;endPalette=end-8;endTexture=end-4;mid=begin+(end-top)/2;bankA=1;bankB=1;return 1;}
