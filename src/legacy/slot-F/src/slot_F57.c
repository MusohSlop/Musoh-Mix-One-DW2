typedef unsigned int U;
typedef struct{int unused[3];unsigned flags;char frames[2][112];}Texture;
typedef struct{Texture*textures[8192];char pad[24];short current,frame,context,bank,buffer[2],depth[2];}Manager;
extern U*WriteFrameBuffer__8CTexturePUiisss(Texture*,U*,int,short,short,short);
U*AddChunk__15CTextureManagerPUiii(Manager*s,U*p,int texture,int frame){if(s->current!=texture||s->frame!=frame){Texture*t=s->textures[texture];if(!(t->flags&1)){s->bank^=1;p=WriteFrameBuffer__8CTexturePUiisss(t,p,s->context,s->buffer[s->bank],s->depth[s->bank],frame);}
{char*address;s->frame=frame;s->current=texture;address=s->textures[texture]->frames[s->context];p[0]=0x40000006;p[1]=(U)address;p+=2;*p++=0x13000000;*p++=0x50000006;}}
return p;}
