extern float Light_stage0[4],Light_stgeffc[4],Light_stgeffd[4],Ambient_stage[4],gZeroVector[4];
extern float *Now_lightp;
extern void sceVu0ScaleVector(float*,float*,float),sceVu0LightColorMatrix(void*,float*,float*,float*,float*),sceVu0ApplyMatrix(float*,void*,float*),sceVu0NormalLightMatrix(void*,float*,float*,float*);
void calc_stage_light_for_stage(void*normal,void*color,void*transform,int dim){
 float direct[4],effect[4];float scale=1.0f;
 if(dim)scale=0.3f;
 sceVu0ScaleVector(direct,Light_stage0,scale);
 sceVu0LightColorMatrix(color,direct,Light_stgeffc,gZeroVector,Ambient_stage);
 if(transform){
  sceVu0ApplyMatrix(direct,transform,Now_lightp);
  sceVu0ApplyMatrix(effect,transform,Light_stgeffd);
  sceVu0NormalLightMatrix(normal,direct,effect,gZeroVector);
 }else sceVu0NormalLightMatrix(normal,Now_lightp,Light_stgeffd,gZeroVector);
}
