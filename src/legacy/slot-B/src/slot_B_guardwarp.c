typedef struct Unit {unsigned char p0[8];signed char block[2];unsigned char p1[0x2c];unsigned short v36,v38,v3a;unsigned char p2[0x64];float pos[4];unsigned char p3[0x110];unsigned char height[1];} Unit;
typedef struct Main {unsigned char p[0x3e30];Unit*player;} Main;
extern Main maindata;
extern int can_warp_block(float*,int);
extern float get_height2(float*,void*,void*,int);
void player_guard_warp(Unit*u){float pos[2];int block[2];block[0]=maindata.player->block[0]-u->block[0];block[1]=maindata.player->block[1]-u->block[1];if(__builtin_abs(block[0])<2&&__builtin_abs(block[1])<2)return;if(block[0]>0)block[0]=maindata.player->block[0]-1;else if(block[0]<0)block[0]=maindata.player->block[0]+1;else block[0]=maindata.player->block[0];if(block[1]>0)block[1]=maindata.player->block[1]-1;else if(block[1]<0)block[1]=maindata.player->block[1]+1;else block[1]=maindata.player->block[1];pos[0]=block[0]*5000.0f+2500.0f;pos[1]=block[1]*5000.0f+2500.0f;if(can_warp_block(pos,1)){u->pos[0]=pos[0];u->pos[2]=pos[1];u->pos[1]=get_height2(u->pos,u->height,0,0);u->v36=640;u->v3a=640;u->v38=640;}}
