extern struct {char pad[0x3e91];unsigned char scenario;} maindata;
extern unsigned char far_col[8][4],sky_col[8][4];
extern int Fog_color[4],Sky_color[4],Sky_bright[4];
extern float Light_cof[4][4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void sceVu0ITOF0Vector(float*,int*),sceVu0FTOI0Vector(int*,float*),sceVu0MulVector(float*,float*,float*),sceVu0ClampVector(float*,float*,float,float),SetClearColor(int,int,int);
#define SetClearColor(r,g,b) (SetClearColor)((unsigned char)(r),(unsigned char)(g),(unsigned char)(b))   /* PC: as defined; the caller passes bytes */
#else
extern void sceVu0ITOF0Vector(float*,int*),sceVu0FTOI0Vector(int*,float*),sceVu0MulVector(float*,float*,float*),sceVu0ClampVector(float*,float*,float,float),SetClearColor(unsigned char,unsigned char,unsigned char);
#endif
void set_cof2light_fscn(void)
{
 int color[4] __attribute__((aligned(16)));
 float vector[4] __attribute__((aligned(16)));
 color[0]=far_col[maindata.scenario][0];color[1]=far_col[maindata.scenario][1];color[2]=far_col[maindata.scenario][2];
 sceVu0ITOF0Vector(vector,color);sceVu0MulVector(vector,vector,Light_cof[3]);sceVu0ClampVector(vector,vector,0.0f,255.0f);sceVu0FTOI0Vector(Fog_color,vector);
 color[0]=sky_col[maindata.scenario][0];color[1]=sky_col[maindata.scenario][1];color[2]=sky_col[maindata.scenario][2];
 sceVu0ITOF0Vector(vector,color);sceVu0MulVector(vector,vector,Light_cof[3]);sceVu0ClampVector(vector,vector,0.0f,255.0f);sceVu0FTOI0Vector(Sky_color,vector);
 vector[2]=vector[1]=vector[0]=128.0f;
 sceVu0MulVector(vector,vector,Light_cof[3]);sceVu0ClampVector(vector,vector,0.0f,255.0f);sceVu0FTOI0Vector(Sky_bright,vector);
 SetClearColor(Fog_color[0],Fog_color[1],Fog_color[2]);
}
