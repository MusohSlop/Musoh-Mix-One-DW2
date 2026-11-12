typedef struct LightInfo {float vector[4];float color[4];} LightInfo;
extern LightInfo gLightInfo[];
extern float Ambient[4];
void set_light_color(int light,float *color){LightInfo *base=gLightInfo;LightInfo *p=base+light;p->color[0]=color[0];p->color[1]=color[1];p->color[2]=color[2];p->color[3]=0;}
void set_light_vector(int light,float *vector){LightInfo *base=gLightInfo;LightInfo *p=base+light;p->vector[0]=vector[0];p->vector[1]=vector[1];p->vector[2]=vector[2];p->vector[3]=1;}
