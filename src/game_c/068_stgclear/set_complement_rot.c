typedef float ReplayVector[4] __attribute__((aligned(16)));
struct Replay {
 char pad[0x7ab0];
 float matrix[54][4][4];
 ReplayVector rotation[54],position[54];
 float baseMatrix[54][4][4],scale[59];
 int count[2];
 char gap[0x9f44-0x9d64];
 int frame[6][12],cell[4][12],direction[4][12];
 int camera[6];
 char gap3[0xa2d4-0xa1fc];
 int map[24];
};
extern struct Replay *cl0buf;
extern void g_IntMinMaxClip(int*,int,int);
extern float g_get_smallmap_height(int,float,float);
extern void g_set_objMatrix(float [4][4], float *, float *, float [4][4], float);
extern float bf_obj_dir[8];
void set_complement_rot(int time){int group,i;g_IntMinMaxClip(&time,1,29);for(group=0;group<2;group++){
 int index=group*12;float t=time;
 for(i=0;i<cl0buf->count[group];i++,index++){
 float target=bf_obj_dir[cl0buf->direction[group][i]];
 float start=bf_obj_dir[cl0buf->direction[group+2][i]];
 float d=target-start;
 if(d< -3.1415927410125732f)d+=6.2831854820251465f;
 if(d>3.1415927410125732f)d-=6.2831854820251465f;
 d=start+d*t/30.0f;
 if(d< -3.1415927410125732f)d+=6.2831854820251465f;
 if(d>3.1415927410125732f)d-=6.2831854820251465f;
 cl0buf->rotation[index][0]=0;cl0buf->rotation[index][1]=d;cl0buf->rotation[index][2]=0;cl0buf->rotation[index][3]=1;
 g_set_objMatrix(cl0buf->matrix[index],cl0buf->rotation[index],cl0buf->position[index],cl0buf->baseMatrix[index],cl0buf->scale[index]);
 }
}}
