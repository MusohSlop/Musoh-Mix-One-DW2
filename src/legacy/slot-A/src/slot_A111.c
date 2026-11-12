typedef struct {int pad[3];float x,y,u,v,z;} Params;
extern char*Stg_wtrp;
void anim_move_water(void){if(Stg_wtrp){Params*p=(Params*)(Stg_wtrp+4);int i;for(i=2;i>=0;i--,p++){p->u+=p->x;p->v+=p->y;if(p->x!=0){if(p->u>=1)p->u-=1;else if(p->u<=-1)p->u+=1;}if(p->y!=0){if(p->v>=1)p->v-=1;else if(p->v<=-1)p->v+=1;}}}}
