#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Unit{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char p[112]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; unsigned char dw2_p_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_p_8c_90[128]; void *dw2_p110[3]; unsigned char dw2_dw2_dw2_p_8c_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_dw2_dw2_p_8c_90_120[128];char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); float pos[4];} Unit;
#else
typedef struct Unit{unsigned char p[0x1a0];float pos[4];} Unit;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct Main{unsigned char p[0x3e30];int dw2_player_off;} Main;   /* the player's unit: DW2_MAIN_UNIT */
extern Main maindata;extern unsigned char block_data[80][80];extern int fptosi(float);
int can_warp_block(float*pos,int unused){signed char test[2],base[2],block[2];float point[2];int found=0,index,i;Unit*player;block[0]=fptosi(pos[0])/1000;block[1]=fptosi(pos[1])/1000;base[0]=(block[0]/5)*5;base[1]=(block[1]/5)*5;index=(block[0]%5)*5+block[1]%5;player=DW2_MAIN_UNIT(Unit,maindata.dw2_player_off);for(i=0;i<25;i++){float dx,dz;index=(index+1)%25;test[0]=base[0]+index/5;test[1]=base[1]+index%5;if(block_data[test[0]][test[1]]&8)continue;point[0]=test[0]*1000.0f+500.0f;point[1]=test[1]*1000.0f+500.0f;dx=player->pos[0]-point[0];dz=player->pos[2]-point[1];if(dx*dx+dz*dz>25000000.0f){pos[0]=point[0];pos[1]=point[1];found=1;break;}}return found;}
#else
typedef struct Main{unsigned char p[0x3e30];Unit*player;} Main;
extern Main maindata;extern unsigned char block_data[80][80];extern int fptosi(float);
int can_warp_block(float*pos,int unused){signed char test[2],base[2],block[2];float point[2];int found=0,index,i;Unit*player;block[0]=fptosi(pos[0])/1000;block[1]=fptosi(pos[1])/1000;base[0]=(block[0]/5)*5;base[1]=(block[1]/5)*5;index=(block[0]%5)*5+block[1]%5;player=maindata.player;for(i=0;i<25;i++){float dx,dz;index=(index+1)%25;test[0]=base[0]+index/5;test[1]=base[1]+index%5;if(block_data[test[0]][test[1]]&8)continue;point[0]=test[0]*1000.0f+500.0f;point[1]=test[1]*1000.0f+500.0f;dx=player->pos[0]-point[0];dz=player->pos[2]-point[1];if(dx*dx+dz*dz>25000000.0f){pos[0]=point[0];pos[1]=point[1];found=1;break;}}return found;}
#endif
