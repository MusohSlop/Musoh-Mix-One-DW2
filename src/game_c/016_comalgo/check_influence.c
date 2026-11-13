struct Def255{unsigned char pad[16],kind,style,state,type;};
struct Unit255{char pad[16];float x,z;char pad24[6];unsigned char from[2],pad32[17],moveMask,pad50[4],flags,pad55[21];struct Def255*definition;};
struct Enemy255{unsigned char active,pad,point[2],flags,dead,mode,style;float x,z;};
extern unsigned char field_wall_data[33][33];
extern int check_wall_and_breakable(unsigned char*,unsigned char*,int,int,int),check_field_over_unit(struct Unit255*,unsigned char*,int);
extern int abs(int);
static inline int nearby255(struct Unit255*p,unsigned char*point){unsigned char from[2];int dx,dz;from[0]=p->from[0];from[1]=p->from[1];dx=abs(from[0]-point[0]);if(dx>=2||abs(from[1]-point[1])>=2)return 1;if(check_field_over_unit(p,point,0))return 1;return 0;}
static inline int wall255(struct Unit255*p,unsigned char*point,int mask){int type;if(p->definition->type==3)type=4;else type=p->moveMask;return check_wall_and_breakable(p->from,point,type,p->flags,mask);}
int check_influence(struct Unit255*p,struct Enemy255*e,int mode){
 int result=0;
 int own=field_wall_data[p->from[0]*2+1][p->from[1]*2+1],other=field_wall_data[e->point[0]*2+1][e->point[1]*2+1];
 if((own&4)&&((unsigned)(p->definition->style-2)<2))goto done;
 if(other&4)goto done;
 if(mode){
  if(!e->flags)goto done;
  if(!(other&8)&&!(own&8)&&!(p->flags&e->flags)&&p->definition->style!=2&&p->definition->style!=3&&(unsigned)(e->style-2)<2)goto done;
 }
 {
 int allow=0;float dx=p->x-e->x,dz=p->z-e->z;
 if(p->definition->state==8){if(dx*dx+dz*dz<2250000.0f)allow=1;else allow=p->from[0]==e->point[0];}
 else if(p->definition->state!=5&&p->definition->kind!=1&&p->definition->kind!=2&&p->definition->state!=7){if(dx*dx+dz*dz<64000000.0f)allow=1;}
 else if(dx*dx+dz*dz<9000000.0f)allow=1;
 if(allow){
  int mask=p->definition->type==3?4:p->moveMask;
  if(((unsigned)(p->definition->style-2)<2||!e->active)&&!check_wall_and_breakable(p->from,e->point,mask,p->flags,e->flags))result=1;
  else if(!wall255(p,e->point,e->flags)&&!nearby255(p,e->point))result=1;
 }

}
done:return result;
}
