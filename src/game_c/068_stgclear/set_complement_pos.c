struct Replay {char pad[0x7ab0];float matrix[54][16],rotation[54][4],position[54][4],baseMatrix[54][16],scale[59];int count[2];char gap[0x9f44-0x9d64];int frame[6][12],cell[6][12];char gap2[0xa1e4-0xa184];int camera[6];char gap3[0xa2d4-0xa1fc];int map[24];};
extern struct Replay *cl0buf;
extern void g_IntMinMaxClip(int*,int,int);
extern float g_get_smallmap_height(int,float,float);
extern void g_set_objMatrix(float*,float*,float*,float*,float);
static inline void WorldPos(float*p,int cell,int map){p[2]=(cell&15)*50-400.0f+25.0f;p[0]=((cell>>4)&15)*50-400.0f+25.0f;p[1]=g_get_smallmap_height(map,p[0],p[2]);}
void set_complement_pos(int time){int group,i;float p[3];g_IntMinMaxClip(&time,1,89);for(group=0;group<2;group++){int index=group*12;float ftime=(float)time;
 for(i=0;i<cl0buf->count[group];i++,index++){
 int cell;
 cl0buf->frame[group][i]=cl0buf->frame[group+4][i]+(cl0buf->frame[group+2][i]-cl0buf->frame[group+4][i])*time/90;
 WorldPos(p,cl0buf->cell[group][i],cl0buf->map[index]);WorldPos(cl0buf->position[index],cl0buf->cell[group+2][i],cl0buf->map[index]);
 p[0]+=(cl0buf->position[index][0]-p[0])*ftime/90.0f;p[1]+=(cl0buf->position[index][1]-p[1])*ftime/90.0f;p[2]+=(cl0buf->position[index][2]-p[2])*ftime/90.0f;
 g_set_objMatrix(cl0buf->matrix[index],cl0buf->rotation[index],p,cl0buf->baseMatrix[index],cl0buf->scale[index]);
 }
 cl0buf->camera[group]=cl0buf->camera[group+4]+(cl0buf->camera[group+2]-cl0buf->camera[group+4])*time/90;
}}
