extern float Light_cof[4][4],Light_chara0[4],Ambient[4],Light_stage0[4],Ambient_stage[4];
struct Light161{float pad[4],direct[4],ambient[4];};
extern struct Light161*Now_lightp;
extern void sceVu0MulVector(float*,float*,float*),sceVu0ScaleVector(float*,float*,float),set_cof2light_vcol(void),set_cof2light_fscn(void);
void set_cof2light(int flags){
 float color[4];
 if(flags&1){sceVu0MulVector(Light_chara0,Now_lightp->direct,Light_cof[0]);sceVu0MulVector(color,Now_lightp->ambient,Light_cof[0]);sceVu0ScaleVector(Ambient,color,128.0f);}
 if(flags&2){sceVu0MulVector(Light_stage0,Now_lightp->direct,Light_cof[1]);sceVu0MulVector(Ambient_stage,Now_lightp->ambient,Light_cof[1]);}
 if(flags&4)set_cof2light_vcol();
 if(flags&8)set_cof2light_fscn();
}
