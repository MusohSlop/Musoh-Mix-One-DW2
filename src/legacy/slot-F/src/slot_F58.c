typedef unsigned int U;
typedef struct{char frames[2][112];char pad[16];int texture,frame,active;}Sprite;
typedef struct{Sprite*items[4096];int count;}Array;
extern U*DisableZBuffer__2PUPUi(U*),*AddChunk__15CTextureManagerPUiii(void*,U*,int,int);
U*RenderSprite__FPUiR15CTextureManagerRQ22CUt9CPtrArray2Z7CSpritei4096(U*p,void*textures,Array*sprites){int i;p=DisableZBuffer__2PUPUi(p);for(i=0;i<sprites->count;i++){Sprite*s=sprites->items[i];if(s->active){char*frame;p=AddChunk__15CTextureManagerPUiii(textures,p,s->texture,0);frame=s->frames[s->frame];p[0]=0x40000007;p[1]=(U)frame;p[2]=0;p[3]=0x50000007;p+=4;}}return p;}
