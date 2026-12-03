typedef struct {char header[32];char vertices[112];} Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list node's next and prev pointers named, the packets 16-aligned (029_effect.h) */
typedef struct Sheet {char header[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Packet packets[2];char pad0[136];int state;char pad1[66];unsigned short counter;char pad2[4];unsigned short texture,u0,v0,u1,v1,u2,v2;char pad3[78];void(*exec)();void(*draw)();} Sheet;
#else
typedef struct Sheet {char header[16];Packet packets[2];char pad0[136];int state;char pad1[66];unsigned short counter;char pad2[4];unsigned short texture,u0,v0,u1,v1,u2,v2;char pad3[78];void(*exec)();void(*draw)();} Sheet;
#endif
extern Sheet *getList(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_sheet_obj(Sheet*,float*,unsigned long long,int,float,float),set_fog_sheet_obj(Sheet*);   /* PC: as defined (the texture a u64) */
#else
extern void set_sheet_obj(Sheet*,float*,int,int,float,float),set_fog_sheet_obj(Sheet*);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void SHEET_VERTEXsetRGBA(void*,int,int,int,int,int),SHEET_VERTEXsetXYZ(void*,int,int,int,unsigned int),Setsheet_objST(Sheet*);
#define SHEET_VERTEXsetXYZ(v,a,b,c,d) (SHEET_VERTEXsetXYZ)(v,a,(unsigned short)(b),(unsigned short)(c),d)   /* PC: as defined; the caller passes halfwords */
#else
extern void SHEET_VERTEXsetRGBA(void*,int,int,int,int,int),SHEET_VERTEXsetXYZ(void*,int,unsigned short,unsigned short,int),Setsheet_objST(Sheet*);
#endif
extern void ExecFogSheet(),DrawFogSheet();
extern int fog_vertices[4][2];
Sheet *GetFogObject(int depth,int texture,int counter) {
 float position[4];
 Sheet *sheet=getList(0);
 int i,j;
 if(!sheet)return 0;
 set_sheet_obj(sheet,position,0,0,10.0f,10.0f);
 set_fog_sheet_obj(sheet);
 sheet->counter=counter;
 sheet->state=0;
 for(i=1;i>=0;i--) {
  void *vertices=sheet->packets[i].vertices;
  for(j=0;j<4;j++) {
   SHEET_VERTEXsetRGBA(vertices,j,250,250,250,0);
   SHEET_VERTEXsetXYZ(vertices,j,fog_vertices[j][0],fog_vertices[j][1],depth);
  }
 }
 sheet->texture=texture;
 sheet->u0=0;sheet->v0=32;sheet->u1=0;sheet->v1=0;sheet->u2=32;sheet->v2=32;
 Setsheet_objST(sheet);
 sheet->exec=ExecFogSheet;sheet->draw=DrawFogSheet;
 return sheet;
}
