typedef struct SheetVertex {float s,t;unsigned int rgba;float q;unsigned short x,y;unsigned int zf;} SheetVertex;
typedef struct SheetPacket {unsigned char header[16];SheetVertex vertex[4];} SheetPacket;
void SHEET_VERTEXsetRGBA(SheetPacket *p,int n,unsigned short r,unsigned short g,unsigned short b,unsigned short a){p->vertex[n].rgba=r|(g<<8)|(b<<16)|(a<<24);p->vertex[n].q=1.0f;}
void SHEET_VERTEXsetAlpha(SheetPacket *p,int n,unsigned int alpha){p->vertex[n].rgba=(p->vertex[n].rgba&0x00ffffff)|(alpha<<24);p->vertex[n].q=1.0f;}
void SHEET_VERTEXsetXYZF(SheetPacket *p,int n,unsigned short x,unsigned short y,unsigned int z,unsigned int fog){p->vertex[n].x=x;p->vertex[n].y=y;p->vertex[n].zf=(z&0xffffff)|(fog<<24);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a sheet-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct SheetInfo {unsigned char unknown[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_unknown10[0x1b0];float st[4][2];} SheetInfo;
#else
typedef struct SheetInfo {unsigned char unknown[0x1c0];float st[4][2];} SheetInfo;
#endif
void SHEET_VERTEXsetSTQ(SheetInfo *sheet,SheetPacket *p,int n,float q){p->vertex[n].s=sheet->st[n][0]*q;p->vertex[n].t=sheet->st[n][1]*q;p->vertex[n].q=q;}
