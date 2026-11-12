typedef float Vector[4] __attribute__((aligned(16)));
extern void get_light_color(int,float*),set_light_color(int,float*),incdec_light_cof(int,float*);
extern struct {char pad[416];float lighting;} _sMotEveData;
void g_EventChangeLight(float brightness,float ambient){Vector color;int i,j;for(i=0;i<3;i++){get_light_color(i,color);for(j=0;j<3;j++){color[j]=color[j]*brightness/100.0f;if(color[j]>243.2f)color[j]=243.2f;}set_light_color(i,color);}_sMotEveData.lighting=ambient/100.0f-1.0f;color[1]=_sMotEveData.lighting;color[0]=_sMotEveData.lighting;color[2]=_sMotEveData.lighting;incdec_light_cof(14,color);}
