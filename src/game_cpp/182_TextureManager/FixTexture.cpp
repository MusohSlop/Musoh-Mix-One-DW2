#pragma interface
/* The size pair occupies one packed word; both components are signed16 values. */
struct TextureHeader{short kind,hasPalette;char pad[8];signed int textureSize:16,paletteSize:16;};
class CTexture{public:TextureHeader*header;char pad[8];unsigned flags;void WriteFrameBufferImmediate(short,short,short);};
class CTextureManager {
public:
 CTexture*textures[0x801c/4];
 short bankA,bankB,start,mid,endPalette,endTexture;
 virtual ~CTextureManager();
 virtual int Init(int,int);
 virtual void Clear();
 void FixTexture(int);
};
void CTextureManager::FixTexture(int index){
 CTexture*t=textures[index];
 if(t->flags&1)return;
 t->WriteFrameBufferImmediate(start,endTexture,0);
 start+=t->header->textureSize>>4;
 if(t->header->hasPalette){endPalette-=t->header->paletteSize>>4;endTexture-=t->header->paletteSize>>4;}
 mid=start+(endPalette-start)/2;
}
