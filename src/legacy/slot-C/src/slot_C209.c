extern void sceVu0ApplyMatrix(float*,const float*,const float*);
extern void sceVu0ScaleVector(float*,const float*,float);
extern void sceVu0FTOI4Vector(int*,const float*);
extern float Fog_inf[6];
float sheetRotTransPers(int*out,const float*matrix,const float*position){
 float vector[4] __attribute__((aligned(16)));float inverse;
 sceVu0ApplyMatrix(vector,matrix,position);
 inverse=1.0f/vector[3];sceVu0ScaleVector(vector,vector,inverse);
 vector[3]=Fog_inf[4]+Fog_inf[5]*inverse;
 if(vector[3]>255.0f)vector[3]=255.0f;else if(vector[3]<0.0f)vector[3]=0.0f;
 vector[2]*=0.0625f;vector[3]*=0.0625f;
 sceVu0FTOI4Vector(out,vector);return inverse;
}
