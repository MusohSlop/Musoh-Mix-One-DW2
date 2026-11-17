typedef float ReplayVector[4] __attribute__((aligned(16)));
struct Replay {
 char pad[0x7ab0];
 float matrix[54][4][4];
 ReplayVector rotation[54],position[54];
 float baseMatrix[54][4][4],scale[59];
 int count[2];
 char gap[0x9f44-0x9d64];
 int frame[6][12],cell[6][12];
 char gap2[0xa1e4-0xa184];
 int camera[6];
 char gap3[0xa2d4-0xa1fc];
 int map[24];
};
extern struct Replay *cl0buf;
extern void g_IntMinMaxClip(int*,int,int);
extern float g_get_smallmap_height(int,float,float);
extern void g_set_objMatrix(float [4][4], float *, float *, float [4][4], float);
#define WORLD_POS(p, cell, map) \
    { \
        int c = (cell); \
        float z = (c & 15) * 50 - 400.0f + 25.0f; \
        float x = ((c >> 4) & 15) * 50 - 400.0f + 25.0f; \
        (p)[2] = z; \
        (p)[0] = x; \
        (p)[1] = g_get_smallmap_height((map), x, z); \
    }

void set_complement_pos(int time){int group,i;ReplayVector p; /* g_set_objMatrix passes this to sceVu0TransMatrix, which loads a full vector. */g_IntMinMaxClip(&time,1,89);for(group=0;group<2;group++){int index=group*12;float ftime=(float)time;
 for(i=0;i<cl0buf->count[group];i++,index++){
 int cell;
 cl0buf->frame[group][i]=cl0buf->frame[group+4][i]+(cl0buf->frame[group+2][i]-cl0buf->frame[group+4][i])*time/90;
 WORLD_POS(p,cl0buf->cell[group][i],cl0buf->map[index]);WORLD_POS(cl0buf->position[index],cl0buf->cell[group+2][i],cl0buf->map[index]);
 p[0]+=(cl0buf->position[index][0]-p[0])*ftime/90.0f;p[1]+=(cl0buf->position[index][1]-p[1])*ftime/90.0f;p[2]+=(cl0buf->position[index][2]-p[2])*ftime/90.0f;
 g_set_objMatrix(cl0buf->matrix[index],cl0buf->rotation[index],p,cl0buf->baseMatrix[index],cl0buf->scale[index]);
 }
 cl0buf->camera[group]=cl0buf->camera[group+4]+(cl0buf->camera[group+2]-cl0buf->camera[group+4])*time/90;
}}
