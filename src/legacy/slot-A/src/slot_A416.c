typedef unsigned char u8;
typedef struct Pos { u8 pad[10]; signed char x, y; u8 pad2[16]; u8 near; u8 active; } Pos;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
typedef struct MainData { u8 pad[15920]; int dw2_player_off; } MainData;   /* the player's unit: DW2_MAIN_UNIT */
extern MainData maindata; extern int abs(int);
int check_player_around_unit(Pos*u){int r=0;if(u->active){if(u->near)r=1;else{int dx=abs(DW2_MAIN_UNIT(Pos,maindata.dw2_player_off)->x-u->x);int dy=abs(DW2_MAIN_UNIT(Pos,maindata.dw2_player_off)->y-u->y);if(dx<6&&dy<6)r=1;}}return r;}
#else
typedef struct MainData { u8 pad[15920]; Pos *player; } MainData;
extern MainData maindata; extern int abs(int);
int check_player_around_unit(Pos*u){int r=0;if(u->active){if(u->near)r=1;else{int dx=abs(maindata.player->x-u->x);int dy=abs(maindata.player->y-u->y);if(dx<6&&dy<6)r=1;}}return r;}
#endif
