extern float Light_cof[4][4];
extern void init_light_cof(int),set_cof2light(int),sceVu0MulVector(float*,float*,float*);
void mul_light_cof(int flags,float*scale){
 init_light_cof(flags);
 if(flags&8)sceVu0MulVector(Light_cof[3],Light_cof[3],scale);
 if(flags&2)sceVu0MulVector(Light_cof[1],Light_cof[1],scale);
 if(flags&4)sceVu0MulVector(Light_cof[2],Light_cof[2],scale);
 if(flags&1)sceVu0MulVector(Light_cof[0],Light_cof[0],scale);
 set_cof2light(flags);
}
