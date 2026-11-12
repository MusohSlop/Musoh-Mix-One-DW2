typedef float Vector[4] __attribute__((aligned(16)));
extern void sceVu0ApplyMatrix(float*,const void*,const float*);
void GetParamPosition__6CLocusPffT1T1T1T1(char*s,float*out,float t,float*a,float*b,float*c,float*d){Vector weights,basis;int i;basis[0]=t*t*t;basis[1]=t*t;basis[3]=1.0f;basis[2]=t;for(i=0;i<3;i++){sceVu0ApplyMatrix(weights,s+4448,basis);out[i]=weights[0]*a[i]+weights[1]*b[i]+weights[2]*c[i]+weights[3]*d[i];}out[3]=d[3];}
