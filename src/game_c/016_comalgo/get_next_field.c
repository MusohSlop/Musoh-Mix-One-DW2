typedef unsigned char U8;typedef unsigned short U16;
union Coord370 { U8 v[2];U16 whole; };
struct Def370{U8 pad0[5],start,end,pad1[11],type,pad2[2],group;};
struct Unit370{float pos[2],prev[2],target[2];U8 pad0[4],dir,nextDir;union Coord370 from,cache,dest,next;U8 units,bit;U16 timer,hp,current,max;U8 team,moveMask,wait,moraleType,pad3,mode,flags,unknown,targetUnit,dead,pad4,kills;U16 timer2,totalKills;int score;U8 pad5[6],failed,pad6;struct Def370*definition;};
extern struct Unit370 group_info[2][255];extern U8 field_wall_data[33][33];
extern int fptosi(float),get_shortest_root(U8*,U8*,U8*,U8*,U8);
static __inline__ int wallxy372(int x,int y){return field_wall_data[x*2+1][y*2+1];}
#define wall370(p) wallxy372((p)[0],(p)[1])
static __inline__ void copy370(U8*dst,U8*src){dst[0]=src[0];dst[1]=src[1];}
static __inline__ int direction370(int*d){int r;if(d[0]==0){if(d[1]==0)r=8;else r=d[1]>0?0:4;}else if(d[0]>0){r=2;if(d[1]!=0)r=d[1]>0?1:3;}else{r=6;if(d[1]!=0)r=d[1]>0?7:5;}return r;}
void get_next_field(struct Unit370*p){
 U8 point[2];int delta[2];struct Unit370*target;int d,flags;
 if(p->moveMask==4){point[0]=p->definition->end>>4;point[1]=p->definition->end&15;if((wall370(point)&p->flags)&&p->cache.whole)copy370(point,p->cache.v);}
 else if(p->unknown){target=&group_info[p->team^1][p->targetUnit];if(target->cache.whole)copy370(point,target->cache.v);else if(p->cache.whole)copy370(point,p->cache.v);else copy370(point,target->from.v);}
 else if(p->targetUnit!=255){point[0]=group_info[p->team^1][p->targetUnit].from.v[0];point[1]=group_info[p->team^1][p->targetUnit].from.v[1];}
 else if(p->definition->type==3){
  point[0]=group_info[p->team][p->definition->group].from.v[0];point[1]=group_info[p->team][p->definition->group].from.v[1];
  p->nextDir=group_info[p->team][p->definition->group].dir;
  if(group_info[p->team][p->definition->group].flags!=p->flags && p->cache.whole)copy370(point,p->cache.v);
 }else if(p->wait==0){point[0]=p->definition->start>>4;point[1]=p->definition->start&15;if((wall370(point)&p->flags)&&p->cache.whole)copy370(point,p->cache.v);}
 else{target=&group_info[p->team^1][p->definition->group];point[0]=fptosi(target->pos[0])/5000;point[1]=fptosi(target->pos[1])/5000;
  if(target->flags&p->flags){if(p->failed&&target->cache.whole)copy370(point,p->cache.v);}
  else if(p->flags&1){if(target->cache.whole)copy370(point,target->cache.v);}
  else if(p->cache.whole)copy370(point,p->cache.v);
 }
 flags=p->flags;
 if(wall370(p->dest.v)&flags){
  if(p->dest.whole==p->from.whole&&(wall370(p->dest.v)&8)){if(flags==1)p->flags=2;else p->flags=1;}
  else if(p->cache.whole)copy370(point,p->cache.v);
 }else if(wall370(point)&flags){
  if(p->dest.whole==p->from.whole&&(wall370(p->dest.v)&8)){if(flags==1)p->flags=2;else p->flags=1;}
  else if(wall370(point)&8)copy370(p->cache.v,point);
  else if(p->cache.whole)copy370(point,p->cache.v);
 }
 {U8*from=p->dest.v;U8*next=p->next.v;
 if(!get_shortest_root(from,point,next,&p->nextDir,p->flags))p->failed=1;
 delta[1]=next[1]-from[1];delta[0]=p->next.v[0]-p->dest.v[0];d=direction370(delta);if(d!=8)p->dir=d;}
}
