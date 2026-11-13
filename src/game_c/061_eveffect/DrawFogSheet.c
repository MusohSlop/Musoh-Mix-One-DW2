typedef struct {char header[32];char vertices[112];} SheetPacket;
typedef struct {char header[16];SheetPacket packets[2];char texture[48];char pad[150];unsigned short alpha;char pad2[6];unsigned short counter;} Sheet;
extern char gVif1Packet[2][32],SheetAlphaADD2[],TestReg[],EffDimxReg[],Tex1RegOn[];
extern void SHEET_VERTEXsetAlpha(void*,int,unsigned int),SHEET_VERTEXsetSTQ(Sheet*,void*,int,float);
extern void sceVif1PkRef(void*,void*,int,int,int,int);
void DrawFogSheet(Sheet *sheet,int frame) {
 SheetPacket *data=&sheet->packets[frame];
 char *packet=gVif1Packet[frame];
 void *vertices=data->vertices;
 unsigned short alpha=sheet->counter>>2;
 unsigned short final_alpha;
 void *texture;
 int i;
 final_alpha=alpha<sheet->alpha?alpha:sheet->alpha;
 texture=sheet->texture;
 for(i=0;i<4;i++) {
  SHEET_VERTEXsetAlpha(vertices,i,final_alpha);
  SHEET_VERTEXsetSTQ(sheet,vertices,i,1.0f);
 }
 sceVif1PkRef(packet,SheetAlphaADD2,6,0,0,0);
 sceVif1PkRef(packet,TestReg,3,0,0,0);
 sceVif1PkRef(packet,texture,3,0,0,0);
 sceVif1PkRef(packet,EffDimxReg,3,0,0,0);
 sceVif1PkRef(packet,Tex1RegOn,3,0,0,0);
 sceVif1PkRef(packet,data,9,0,0,0);
}
