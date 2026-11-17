typedef unsigned long long u64;
typedef unsigned short u16;
typedef struct Vertex611{u64 color;u16 u,v;unsigned pad;u16 x,y;unsigned z;} Vertex611;
typedef struct Quad611{u64 texture,primitive;Vertex611 v[4];} Quad611;
typedef struct Packet611{unsigned header[4];u64 tag[2];Quad611 quad;} Packet611;
typedef struct Font611{int u,v;unsigned columns;} Font611;
extern unsigned char mojimember[3][48];
extern unsigned mojinummax[3],OFontUVSize[3];
extern Font611 mojitb[3];
extern volatile int gScreenX,gScreenY,gResV_div;
extern u64 VGT_TAG[2];
extern u64 OTexGet(int,int);
extern void KPutsSetRGBAll(Quad611*,int);
static inline unsigned FindGlyph(unsigned char character,int font){unsigned i,limit=mojinummax[font];unsigned char *chars=mojimember[font];for(i=0;i<limit;i++,chars++)if(character==*chars)break;return i<limit?i:48;}
int OMakeMsgVifgt(int character,Packet611*p,unsigned size,int font,int x,int y){
 unsigned glyph=FindGlyph(character,font);
 Quad611*q;
 if(glyph==48)return 0;
 p->tag[0]=VGT_TAG[0];p->header[1]=0;p->header[2]=0;p->header[0]=0x11000000;p->header[3]=0x50000008;p->tag[1]=VGT_TAG[1];q=&p->quad;
 q->texture=OTexGet(97,font);q->primitive=0x31c;KPutsSetRGBAll(q,15);
 {int left=gScreenX+x,top=gScreenY+y/gResV_div;unsigned height=size/gResV_div;
 q->v[3].z=65535;q->v[0].z=65535;q->v[1].z=65535;q->v[2].z=65535;
 q->v[2].x=q->v[0].x=left<<4;q->v[3].x=q->v[1].x=(left+size)<<4;
 q->v[1].y=q->v[0].y=top<<4;q->v[3].y=q->v[2].y=(top+height)<<4;
 }
 {unsigned step=OFontUVSize[font];int width=step-2;
  unsigned u=mojitb[font].u+(glyph%mojitb[font].columns)*step;
  unsigned v=mojitb[font].v+(glyph/mojitb[font].columns)*step;
  y=v+1;x=u+1;
  q->v[3].v=(y+width)<<4;q->v[1].v=y<<4;q->v[2].u=x<<4;q->v[3].u=(x+width)<<4;
  q->v[0].u=x<<4;q->v[0].v=y<<4;q->v[1].u=(x+width)<<4;q->v[2].v=(y+width)<<4;
 }
 return 1;
}
