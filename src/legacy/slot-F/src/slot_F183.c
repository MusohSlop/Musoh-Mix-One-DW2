typedef float Vector[4] __attribute__((aligned(16)));
extern void sceVu0ApplyMatrix(float*,float(*)[4],float*),sceVu0ClampVector(float*,float*,float,float),sceVu0MulVector(float*,float*,float*);
void sceVu0ParallelLight__2CSPfPA3_fT2T1T1(float*out,float light[4][4],float color[4][4],float*normal,float*scale){Vector temp;sceVu0ApplyMatrix(temp,light,normal);sceVu0ClampVector(temp,temp,0.0f,1.0f);sceVu0ApplyMatrix(temp,color,temp);sceVu0MulVector(temp,scale,temp);sceVu0ClampVector(out,temp,0.0f,255.0f);}
