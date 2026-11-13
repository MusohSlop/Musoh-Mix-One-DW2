typedef struct Unit{unsigned char pad[0x18];unsigned char unit_id,group_id,pad1[2],inactive,active,pad2[3],flags;unsigned char pad3[0x1e];float desired;unsigned char pad4[0x50];float angle;unsigned char pad5[0x108];float pos[4];unsigned char tail[0xa0];}Unit;
typedef struct Group{Unit unit[9];unsigned char pad[16];}Group;
extern Group*unit_group;extern int get_direction(float*,float*,float*);
static __inline__ float normalize(float a){float result=a;if(a>3.1415927f)result=a-6.2831855f;else if(a<=-3.1415927f)result=a+6.2831855f;return result;}
void rotate_force(Unit*u){if(u->flags&128){Unit*t=&unit_group[u->group_id].unit[u->unit_id];if(!t->inactive&&t->active){float dir[4];if(!get_direction(dir,u->pos,t->pos)){float old=u->angle,delta;u->desired=dir[0];delta=normalize(dir[0]-old);if(delta< -0.174532935f)dir[0]=normalize(old-0.174532935f);else if(delta>0.174532935f)dir[0]=normalize(old+0.174532935f);u->angle=dir[0];}}else u->flags&=127;}}
