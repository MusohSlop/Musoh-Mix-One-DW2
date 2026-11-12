struct Local690{float position[4],color[4];int active,time;char pad[8];};
extern struct Local690 gLocalLight[1];extern float gLightInfo[6][4],Ambient[4],NLMATRIX[4][4],NCMATRIX[4][4];
extern void sceVu0NormalLightMatrix(float (*)[4],float*,float*,float*),sceVu0LightColorMatrix(float (*)[4],float*,float*,float*,float*);
void SetLight(void){struct Local690*p=gLocalLight;int i;for(i=0;i<1;i++,p++){if(p->active>0){if(--p->time==0){p->active=0;p->time=0;}}}sceVu0NormalLightMatrix(NLMATRIX,gLightInfo[0],gLightInfo[2],gLightInfo[4]);sceVu0LightColorMatrix(NCMATRIX,gLightInfo[1],gLightInfo[3],gLightInfo[5],Ambient);}
