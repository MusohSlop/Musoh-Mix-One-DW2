typedef unsigned char u8;
typedef struct Pos { u8 pad[10]; signed char x, y; u8 pad2[16]; u8 near; u8 active; } Pos;
typedef struct MainData { u8 pad[15920]; Pos *player; } MainData;
extern MainData maindata; extern int abs(int);
int check_player_around_unit(Pos*u){int r=0;if(u->active){if(u->near)r=1;else{int dx=abs(maindata.player->x-u->x);int dy=abs(maindata.player->y-u->y);if(dx<6&&dy<6)r=1;}}return r;}
