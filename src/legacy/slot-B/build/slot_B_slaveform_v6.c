#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"   /* the PC build's Modifications (PC only: a legacy unit has no include path) */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the mount is a frame: its motion kind at 0x58 on x86-64 (as slot_B_reachpos) */
typedef struct Motion{unsigned char p[__SIZEOF_POINTER__ == 8 ? 0x58 : 0x3c];unsigned short kind;}Motion;
#else
typedef struct Motion{unsigned char p[0x3c];unsigned short kind;}Motion;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_field_layout.h"
typedef struct Unit {
    float dst[2];
    unsigned char pad08[0x4c - 8];
    unsigned char speed;
    unsigned char pad4d[0x70 - 0x4d];
    void *motions;
    unsigned int *flags;
    void *animations, *animation, *motion_set, *ride;
    Motion *motion;                 /* mount's frame */
    unsigned short type, next_motion;
    Dw2FieldTransform transform;
    float pos[4];
    Dw2FieldMemberTail tail;
    Dw2FieldMember followers[DW2_FIELD_MEMBERS - 1];
    Dw2FieldGroupState state;
    unsigned char *meta;            /* only read on the leader */
} Unit;
DW2_FIELD_GROUP_VIEW(Unit);
DW2_FIELD_CHECK(FormationFlags, DW2_FIELD_OFFSET(Unit, flags, 0x74, 0x78));
DW2_FIELD_CHECK(FormationMount, DW2_FIELD_OFFSET(Unit, motion, 0x88, 0xa0));
DW2_FIELD_CHECK(FormationType, DW2_FIELD_OFFSET(Unit, type, 0x8c, 0xa8));
DW2_FIELD_CHECK(FormationPosition, DW2_FIELD_OFFSET(Unit, pos, 0x1a0, 0x1d0));
DW2_FIELD_CHECK(FormationData, DW2_FIELD_OFFSET(Unit, meta, 0x14dc, 0x1720));
#else
typedef struct Unit{float dst[2];unsigned char p[0x44];unsigned char speed;unsigned char p2[0x27];unsigned int*flags;unsigned char p3[16];Motion*motion;unsigned short type;unsigned char p4[0x112];float pos[4];unsigned char p5[0x132c];unsigned char*meta;}Unit;
#endif
extern unsigned char block_data[80][80];extern int fptosi(float),reach_pos_unit(Unit*,float*),move_to_target_org(Unit*,float*,int);extern void rotate_direction_unit(Unit*,float);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: BODYGUARD FORMATION (0x237e90): the next byte of the leader's data decides */
void slave_move_to_form(Unit*u,Unit*leader){float d[4],point[2],dist,angle; signed char cell[2];int active,mode,arrived;if(!leader->meta[MOD_PICK(GUARD_FORMATION,0x10,0x11)]){d[0]=leader->pos[0]-u->pos[0];d[2]=leader->pos[2]-u->pos[2];dist=d[0]*d[0]+d[2]*d[2];active=0;if(u->type>=1&&u->type<=5)active=1;else if((*u->flags&0x08000000)&&u->motion)active=u->motion->kind>=7&&u->motion->kind<=13;if(active)dist-=640000.0f;else dist-=1440000.0f;if(dist>0.0f){mode=leader->speed;if(!reach_pos_unit(u,leader->pos))move_to_target_org(u,leader->pos,mode);}}else{d[0]=u->dst[0];point[0]=d[0];d[1]=0;d[2]=u->dst[1];d[3]=0;point[1]=d[2];angle=leader->dst[0];mode=2;arrived=0;cell[0]=fptosi(d[0])/1000;cell[1]=fptosi(d[2])/1000;if(block_data[cell[0]][cell[1]]&0x82)mode=1;if(!reach_pos_unit(u,d))move_to_target_org(u,d,mode);else arrived=1;if(arrived){if(*u->flags&0x08000000){if(u->motion->kind<7)rotate_direction_unit(u,angle);}else rotate_direction_unit(u,angle);}}}
#else
void slave_move_to_form(Unit*u,Unit*leader){float d[4],point[2],dist,angle; signed char cell[2];int active,mode,arrived;if(!leader->meta[0x10]){d[0]=leader->pos[0]-u->pos[0];d[2]=leader->pos[2]-u->pos[2];dist=d[0]*d[0]+d[2]*d[2];active=0;if(u->type>=1&&u->type<=5)active=1;else if((*u->flags&0x08000000)&&u->motion)active=u->motion->kind>=7&&u->motion->kind<=13;if(active)dist-=640000.0f;else dist-=1440000.0f;if(dist>0.0f){mode=leader->speed;if(!reach_pos_unit(u,leader->pos))move_to_target_org(u,leader->pos,mode);}}else{d[0]=u->dst[0];point[0]=d[0];d[1]=0;d[2]=u->dst[1];d[3]=0;point[1]=d[2];angle=leader->dst[0];mode=2;arrived=0;cell[0]=fptosi(d[0])/1000;cell[1]=fptosi(d[2])/1000;if(block_data[cell[0]][cell[1]]&0x82)mode=1;if(!reach_pos_unit(u,d))move_to_target_org(u,d,mode);else arrived=1;if(arrived){if(*u->flags&0x08000000){if(u->motion->kind<7)rotate_direction_unit(u,angle);}else rotate_direction_unit(u,angle);}}}
#endif
