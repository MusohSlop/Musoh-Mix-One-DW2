typedef unsigned char u8;
typedef struct {u8 pad[25];u8 target;u8 gap[2];u8 dead;u8 rest[563];} Unit;
typedef struct {Unit units[9];u8 side,selected;short id;unsigned short detached;u8 pad[6];u8*state;} Group;
typedef struct {u8 pad[38];u8 active;u8 gap[3];short soldiers,wounded;u8 gap2[5];u8 target;u8 gap3;u8 group;u8 end[26];} Info;
extern Group *unit_group;
extern Info group_info[2][255];
extern void dead_check(Info*,int),set_from_unit_group(Info*,Group*);
extern int check_player_around(Info*);
void unit_to_group(Group*g){Info*p;if(g->detached||g->id>=255)return;p=&group_info[g->side][g->id];if(!p->active||(!g->state[18]&&p->soldiers<=0)){p->active=0;p->wounded=0;p->soldiers=0;g->id=255;g->detached=1;p->group=145;p->target=(u8)unit_group[g->units[0].target].id;if(!g->units[g->selected].dead)return dead_check(p,g->selected);else return dead_check(p,9);}if(check_player_around(p))return;if(!g->state[18])return;return set_from_unit_group(p,g);}
