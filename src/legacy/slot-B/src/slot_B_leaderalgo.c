#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits */
#else
#define DW2_SLOT(lv) (lv)          /* the PS2: the byte (a legacy unit has no include path) */
#define DW2_SLOT_SET(lv, v) ((lv) = (v))
#define DW2_FIELD_SLOTS 145
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {float x,z;char pad[16];float angle;char gap[2];unsigned char cell[2];char gap2[6];signed char kind;char gap3[9];unsigned char side,mode,unknown,target,index,unit_index,health;char gap4[21];DW2_REL32(unsigned char) data;} Group;
#else
typedef struct {float x,z;char pad[16];float angle;char gap[2];unsigned char cell[2];char gap2[6];signed char kind;char gap3[9];unsigned char side,mode,unknown,target,index,unit_index,health;char gap4[21];unsigned char*data;} Group;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pre[8];signed char cell[2],block[2];char gap[9];unsigned char side;char gap2[3];unsigned char enemy,mode;char gap3[49];unsigned char health;char gap4[__SIZEOF_POINTER__ == 8 ? 71 + 0x20 : 71];float angle;char gap5[8];float pos[4];} Unit;   /* (64-bit: the frame at 0x50: angle at 0xb4, pos at 0xc0) */
#else
typedef struct {char pre[8];signed char cell[2],block[2];char gap[9];unsigned char side;char gap2[3];unsigned char enemy,mode;char gap3[49];unsigned char health;char gap4[71];float angle;char gap5[8];float pos[4];} Unit;
#endif
extern Group group_info[2][255];extern int fptosi(float);
extern void change_map_info_group(unsigned char*,signed char*,int,int);
extern void leader_algo_spart_move_normal_unit(Group*,Unit*,void*,int),leader_algo_normal_unit(Group*,Unit*,void*,int),leader_algo_attack_unit(Group*,Unit*,void*,int),common_algo_battle1_unit(Group*,Unit*,void*,int),common_algo_battle2_unit(Group*,Unit*,void*,int),leader_algo_retreat_unit(Group*,Unit*,void*,int),leader_algo_evacuate_unit(Group*,Unit*,void*,int);
static inline float wrap(float a){if(a>3.14159265f)a-=6.2831853f;else if(a<=-3.14159265f)a+=6.2831853f;return a;}
void leader_algo(Group*g,Unit*u,void*context){int enemy;
 u->cell[0]=fptosi(u->pos[0])/5000;u->cell[1]=fptosi(u->pos[2])/5000;
 u->block[0]=fptosi(u->pos[0])/1000;u->block[1]=fptosi(u->pos[2])/1000;
 {float a=u->angle;g->angle=wrap(a);}
 if(g->cell[0]!=u->cell[0]||g->cell[1]!=u->cell[1]){change_map_info_group(g->cell,u->cell,g->side,g->kind);g->cell[0]=u->cell[0];g->cell[1]=u->cell[1];}
 g->x=u->pos[0];g->z=u->pos[2];
 if(g->mode==2){if(u->mode!=2&&u->mode!=3){u->mode=2;DW2_SLOT_SET(u->enemy,DW2_SLOT(group_info[g->side^1][g->target].unit_index));}}
 else if(g->mode==4)u->mode=5;
 else if(u->mode==4||u->mode==5){if(g->mode==0)u->mode=0;else if(g->mode==1)u->mode=1;}
 enemy=u->side^1;g->health=u->health;
 switch(u->mode){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 case 0:if(DW2_REL(g->data)[19]==3)return leader_algo_spart_move_normal_unit(g,u,context,enemy);return leader_algo_normal_unit(g,u,context,enemy);
#else
 case 0:if(g->data[19]==3)return leader_algo_spart_move_normal_unit(g,u,context,enemy);return leader_algo_normal_unit(g,u,context,enemy);
#endif
 case 1:return leader_algo_attack_unit(g,u,context,enemy);
 case 2:return common_algo_battle1_unit(g,u,context,enemy);
 case 3:return common_algo_battle2_unit(g,u,context,enemy);
 case 4:return leader_algo_retreat_unit(g,u,context,enemy);
 case 5:return leader_algo_evacuate_unit(g,u,context,enemy);
 default:return;
 }
}
