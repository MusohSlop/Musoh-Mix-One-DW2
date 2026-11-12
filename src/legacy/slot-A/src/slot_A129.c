struct Particle {float pos[4],vel[4],size,rot;unsigned char alpha;char pad[7];};
struct Effect {char pad[96];int index;char pad2[12];struct Particle spark[10][20];};
extern void sceVu0CopyVector(void*,const void*),sceVu0Normalize(void*,const void*);
extern float sceVu0InnerProduct(const void*,const void*);
extern int rand(void);
void SetSpark__9CEffect3DPf(struct Effect*s,float*pos){int i;struct Particle*d=s->spark[s->index];for(i=0;i<20;i++,d++){float*v;sceVu0CopyVector(d->pos,pos);do{d->vel[0]=5-rand()%10;v=d->vel;v[1]=3-rand()%10;v[2]=5-rand()%10;v[3]=0;sceVu0Normalize(v,v);}while(sceVu0InnerProduct(v,v)==0.0f);d->alpha=128;}if(s->index<9)s->index++;else s->index=0;}
