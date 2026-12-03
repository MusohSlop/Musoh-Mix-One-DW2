#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_10[416];float rotation[4];char pad1[32];float scale[4];char pad2[20];unsigned short texture,start,end;} Sheet;
#else
typedef struct {char pad[432];float rotation[4];char pad1[32];float scale[4];char pad2[20];unsigned short texture,start,end;} Sheet;
#endif
extern void Setsheet_objST(Sheet*);extern int rand(void);
void ExecSmokeOne(Sheet *sheet) {
 float angle,scale;unsigned texture;
 Setsheet_objST(sheet);
 angle=sheet->rotation[2]+0.06981316953897476f;
 if(angle>3.1415927410125732f)angle=-3.1415927410125732f;
 else if(angle<-3.1415927410125732f)angle=3.1415927410125732f;
 sheet->rotation[2]=angle;
 scale=sheet->scale[0];
 if(rand()%10>=5) {scale*=1.01f;if(scale>1.4f)scale=1.4f;}
 else {scale*=0.99f;if(scale<1.0f)scale=1.0f;}
 sheet->scale[0]=scale;sheet->scale[1]=scale;sheet->scale[2]=scale;sheet->scale[3]=1.0f;
 texture=sheet->texture+1;
 if(texture>=sheet->end)texture=sheet->start;
 sheet->texture=texture;
}
