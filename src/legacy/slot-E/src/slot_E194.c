typedef unsigned long long u64;
typedef struct {char header[32];char vertices[112];} Packet;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list node's next and prev pointers named, the packets 16-aligned (029_effect.h) */
typedef struct Sheet {char header[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Packet packets[2];char texture[48];float position[4];char pad0[72];int state;char pad1[52];unsigned short type,mode;char pad4[8];unsigned short flag,counter,field512,kind,texture_id,u0,v0,u1,v1,u2,v2;char pad2[14];float velocity[4];char pad3[48];void(*exec)();void(*draw)();} Sheet;
#else
typedef struct Sheet {char header[16];Packet packets[2];char texture[48];float position[4];char pad0[72];int state;char pad1[52];unsigned short type,mode;char pad4[8];unsigned short flag,counter,field512,kind,texture_id,u0,v0,u1,v1,u2,v2;char pad2[14];float velocity[4];char pad3[48];void(*exec)();void(*draw)();} Sheet;
#endif
extern Sheet *getList(int);
extern void set_sheet_obj(Sheet*,float*,u64,unsigned short,float,float),set_fog_sheet_obj(Sheet*),SHEET_VERTEXsetRGBA(void*,int,int,int,int,unsigned short),Setsheet_objST(Sheet*),sceVu0ScaleVector(float*,float*,float);
extern void ExecEventFogOne(),DrawEventFogOne();
extern float g_fFogYPos[7],g_fFogSpeed[7];
extern u64 SMOKE1_TEX;
extern void ExecEvFireSmokeShipOne();
extern int rand(void);
void InitEvFireSmokeShipOne(float *position,int type,int alpha,unsigned short counter) {
 Sheet *sheet=getList(2);
 int i,j;
 if(!sheet)return;
 set_sheet_obj(sheet,position,SMOKE1_TEX,(unsigned short)alpha,500.0f,500.0f);
 set_fog_sheet_obj(sheet);
 sheet->field512=255;
 if(type==2) {
  for(i=1;i>=0;i--) {
   void *vertices=sheet->packets[i].vertices;
   for(j=0;j<4;j++)SHEET_VERTEXsetRGBA(vertices,j,255,150,150,(unsigned short)alpha);
  }
  sheet->field512=150;
 }
 sheet->type=type;sheet->counter=counter;sheet->state=0;sheet->mode=1;
 sheet->velocity[0]=3.8f;sheet->velocity[1]=-8.0f;sheet->velocity[2]=0.3f;sheet->velocity[3]=0;
 sheet->texture_id=rand()%30;sheet->u0=0;sheet->v0=32;sheet->u1=3;sheet->v1=0;sheet->u2=32;sheet->v2=32;
 Setsheet_objST(sheet);
 sheet->flag=1;sheet->exec=ExecEvFireSmokeShipOne;
}
