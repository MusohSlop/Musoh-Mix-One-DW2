typedef struct {float v[4];} Vector __attribute__((aligned(16)));
extern float no_ambient[4],Light_cof[4][4];
extern void sceVu0MulVector(float*,float*,float*);
void set_cof2light_vcol(void){Vector v={{0.9f,0.9f,0.9f,1.0f}};sceVu0MulVector(no_ambient,v.v,Light_cof[2]);}
