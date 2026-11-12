extern void sceVu0ApplyMatrix(float*,const float*,const float*);
extern void sceVu0ScaleVector(float*,const float*,float);
extern void sceVu0FTOI4Vector(int*,const float*);
extern float Fog_inf[6];
float sheetRotTransPersLow(int*out,const float*matrix,const float*position){
 float vector[4] __attribute__((aligned(16)));float inverse,fog;
 sceVu0ApplyMatrix(vector,matrix,position);
 inverse=1.0f/vector[3];sceVu0ScaleVector(vector,vector,inverse);
 fog=Fog_inf[4]+Fog_inf[5]*inverse;
 if(fog>255.0f)fog=255.0f;else if(fog<0.0f)fog=0.0f;
 vector[3]=fog*0.0625f;sceVu0FTOI4Vector(out,vector);return inverse;
}
