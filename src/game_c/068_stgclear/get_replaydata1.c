#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define CL0_GROW 0x120 /* France: the Clear0 work area before the replay matrices is 288 B larger */
#elif DW2_REGION == DW2_REGION_DE
#define CL0_GROW 0x900 /* Germany: 2304 B larger */
#else
#define CL0_GROW 0
#endif
/* Europe runs at 50 Hz: frame counts are x5/6 there. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
/* Draft from root_assist replay1_reverse.c (self-contained layout). */
typedef float Vec[4] __attribute__((aligned(16)));typedef unsigned char u8;typedef unsigned short u16;
struct Clear0{char prefix[0x7ab0 + CL0_GROW];float matrices[54][16];Vec rotation[54],position[54];float objects[54][16],scale[54];int state,x,y,time,unknown,counts[2],replay_index[2][12],leaders[2][12],indices[2][12],ranks[2][12],opponent[2][12],stars[2][12];char gap[192];int code[2][12];char gap2[96];int direction[2][12];char gap3[96];int power[2];char gap4[16];int flags[54],models[54];};
struct Replay{u16 health[200];u8 point[200];int group,unknown,death,leave;char tail[40];};
struct MainData{struct Replay records[2][12];};
struct GroupState{char prefix[4];u8 direction;char gap[11];u8 special;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Group{char prefix[52];u8 flag;char gap[23];DW2_REL32(struct GroupState) state;};
#else
struct Group{char prefix[52];u8 flag;char gap[23];struct GroupState*state;};
#endif
extern struct Clear0*cl0buf;extern struct MainData maindata;extern struct Group group_info[2][255];extern int bf_team[2];extern float bf_obj_dir[];
extern int g_get_smallmap_dir(float,float);extern float g_get_smallmap_height(int,float,float);extern void g_set_objMatrix(float*,float*,float*,float*,float),set_leader_index(int,int),g_IntMinMaxClip(int*,int,int);
void get_replaydata1(int frame,int update){int j;int i;int k;int total;int count;int index;struct Replay* r;struct Group* g;
 frame=cl0buf->time<frame?cl0buf->time:frame;
 for(i=0;i<2;i++){
 cl0buf->power[i]=0;count=0;
 for(j=0;j<cl0buf->counts[i];j++){
 index=i*12+j;cl0buf->flags[index]=0;
 r=&maindata.records[i][cl0buf->replay_index[i][j]];
 total=r->point[frame];cl0buf->code[i][j]=total;
 if(update){
 g=&group_info[i][r->group];
 cl0buf->position[index][0]=(float)(((total&0xf0)>>4)*50)-400.0f+25.0f;
 cl0buf->position[index][2]=(float)((total&15)*50)-400.0f+25.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(frame==0)cl0buf->direction[i][j]=DW2_REL(g->state)->direction;
#else
 if(frame==0)cl0buf->direction[i][j]=g->state->direction;
#endif
 for(k=frame;k<=cl0buf->time;k++)if(r->point[k]!=total){total=g_get_smallmap_dir((float)((r->point[k]>>4)-((total>>4)&15))*50.0f,(float)((r->point[k]&15)-(total&15))*50.0f);if(total>=0)cl0buf->direction[i][j]=total;break;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(!DW2_REL(g->state)->special){cl0buf->models[index]=4;cl0buf->scale[index]=1.0f;}
#else
 if(!g->state->special){cl0buf->models[index]=4;cl0buf->scale[index]=1.0f;}
#endif
 else{cl0buf->models[index]=bf_team[i];if(!g->flag)cl0buf->scale[index]=1.0f;else cl0buf->scale[index]=0.7f;}
 {float x=cl0buf->position[index][0],z=cl0buf->position[index][2];cl0buf->position[index][1]=g_get_smallmap_height(cl0buf->models[index],x,z);}
 cl0buf->rotation[index][0]=0;cl0buf->rotation[index][1]=bf_obj_dir[cl0buf->direction[i][j]];cl0buf->rotation[index][2]=0;cl0buf->rotation[index][3]=1.0f;
 g_set_objMatrix(cl0buf->matrices[index],cl0buf->rotation[index],cl0buf->position[index],cl0buf->objects[index],cl0buf->scale[index]);
 count++;
 switch(cl0buf->ranks[i][j]){
 case 0:break;case 1:count--;break;
 case 2:if(frame>=r->death/FR(1800)){cl0buf->flags[index]=1;cl0buf->ranks[i][j]=5;cl0buf->ranks[i^1][cl0buf->opponent[i][j]]=1;cl0buf->flags[(i^1)*12+cl0buf->opponent[i][j]]=0;set_leader_index(i,frame);}break;
 case 3:count--;if(frame<r->death/FR(1800))cl0buf->flags[index]=0;else{cl0buf->flags[index]=1;cl0buf->ranks[i][j]=5;set_leader_index(i,frame);}break;
 case 4:case 5:if(frame<r->leave/FR(1800))cl0buf->flags[index]=1;else{cl0buf->ranks[i][j]=0;cl0buf->flags[index]=0;}break;
 }
 }
 if(cl0buf->ranks[i][j]>=4){total=r->health[frame];g_IntMinMaxClip(&total,0,898);cl0buf->stars[i][j]=total/100;g_IntMinMaxClip(&cl0buf->stars[i][j],0,8);cl0buf->power[i]+=total;}else cl0buf->stars[i][j]=0;
 }
 if(count>0)cl0buf->power[i]/=count;
 }
}
