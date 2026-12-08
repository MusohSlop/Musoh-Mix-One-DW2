/* First complete SDK-assisted body; only IEEE abs is reconstructed SDK assembly. */
#include "ee_macros.h"
#include "036_collisionf.h"
#include "field_slots.h"   /* EVERY UNIT DRAWN: a slot of up to 16 bits (DW2_SLOT: the byte on the PS2) */
typedef unsigned int U;
typedef CVector Vector;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char prefix[0x16];
    unsigned char weapon, type;
    char gap18[2];
    unsigned char category, army;
    char gap1c[0x1a];
    unsigned short targetIndex;
    unsigned short targetHistory[2];
    char gap3c[0x10];
    unsigned char moveMode;
    char gap4d[35]; void *dw2_p70;
    U *status;
    char gap78[0]; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_gap78_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_gap78_8c_90[4];
    float desiredHeading;
    char gap98[120]; void *dw2_p110[3]; char dw2_gap98_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_gap98_120[128];
    Vector position;
    char gap1b0[0x34];
    U state;
    char gap1e8[4];
    short moveX, moveZ;
    char gap1f0[12]; void *dw2_p1fc; char dw2_gap1f0_200[28]; void *dw2_p21c; char dw2_gap1f0_220[48];
} Unit;
#else
typedef struct {
    char prefix[0x16];
    unsigned char weapon, type;
    char gap18[2];
    unsigned char category, army;
    char gap1c[0x1a];
    unsigned short targetIndex;
    unsigned short targetHistory[2];
    char gap3c[0x10];
    unsigned char moveMode;
    char gap4d[0x27];
    U *status;
    char gap78[0x1c];
    float desiredHeading;
    char gap98[0x108];
    Vector position;
    char gap1b0[0x34];
    U state;
    char gap1e8[4];
    short moveX, moveZ;
    char gap1f0[0x60];
} Unit;
#endif
typedef struct {
    char prefix[0x13];
    unsigned char appear;
} GroupData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char prefix[112]; void *dw2_p70; void *dw2_p74; void *dw2_p78; void *dw2_p7c; void *dw2_p80; void *dw2_p84; void *dw2_p88; char dw2_prefix_8c[4]; char dw2_a90[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_90[128]; void *dw2_p110[3]; char dw2_dw2_prefix_90_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_90_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_1a0[92]; void *dw2_p1fc; char dw2_prefix_200[28]; void *dw2_p21c; char dw2_prefix_220[160]; void *dw2_p2c0; void *dw2_p2c4; void *dw2_p2c8; void *dw2_p2cc; void *dw2_p2d0; void *dw2_p2d4; void *dw2_p2d8; char dw2_prefix_2dc[4]; char dw2_a2e0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_2e0[128]; void *dw2_p360[3]; char dw2_dw2_prefix_2e0_36c[4]; char dw2_a370[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_2e0_370[128]; char dw2_a3f0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_3f0[92]; void *dw2_p44c; char dw2_prefix_450[28]; void *dw2_p46c; char dw2_prefix_470[160]; void *dw2_p510; void *dw2_p514; void *dw2_p518; void *dw2_p51c; void *dw2_p520; void *dw2_p524; void *dw2_p528; char dw2_prefix_52c[4]; char dw2_a530[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_530[128]; void *dw2_p5b0[3]; char dw2_dw2_prefix_530_5bc[4]; char dw2_a5c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_530_5c0[128]; char dw2_a640[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_640[92]; void *dw2_p69c; char dw2_prefix_6a0[28]; void *dw2_p6bc; char dw2_prefix_6c0[160]; void *dw2_p760; void *dw2_p764; void *dw2_p768; void *dw2_p76c; void *dw2_p770; void *dw2_p774; void *dw2_p778; char dw2_prefix_77c[4]; char dw2_a780[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_780[128]; void *dw2_p800[3]; char dw2_dw2_prefix_780_80c[4]; char dw2_a810[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_780_810[128]; char dw2_a890[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_890[92]; void *dw2_p8ec; char dw2_prefix_8f0[28]; void *dw2_p90c; char dw2_prefix_910[160]; void *dw2_p9b0; void *dw2_p9b4; void *dw2_p9b8; void *dw2_p9bc; void *dw2_p9c0; void *dw2_p9c4; void *dw2_p9c8; char dw2_prefix_9cc[4]; char dw2_a9d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_9d0[128]; void *dw2_pa50[3]; char dw2_dw2_prefix_9d0_a5c[4]; char dw2_aa60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_9d0_a60[128]; char dw2_aae0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_ae0[92]; void *dw2_pb3c; char dw2_prefix_b40[28]; void *dw2_pb5c; char dw2_prefix_b60[160]; void *dw2_pc00; void *dw2_pc04; void *dw2_pc08; void *dw2_pc0c; void *dw2_pc10; void *dw2_pc14; void *dw2_pc18; char dw2_prefix_c1c[4]; char dw2_ac20[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_c20[128]; void *dw2_pca0[3]; char dw2_dw2_prefix_c20_cac[4]; char dw2_acb0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_c20_cb0[128]; char dw2_ad30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_d30[92]; void *dw2_pd8c; char dw2_prefix_d90[28]; void *dw2_pdac; char dw2_prefix_db0[160]; void *dw2_pe50; void *dw2_pe54; void *dw2_pe58; void *dw2_pe5c; void *dw2_pe60; void *dw2_pe64; void *dw2_pe68; char dw2_prefix_e6c[4]; char dw2_ae70[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_e70[128]; void *dw2_pef0[3]; char dw2_dw2_prefix_e70_efc[4]; char dw2_af00[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_e70_f00[128]; char dw2_af80[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_f80[92]; void *dw2_pfdc; char dw2_prefix_fe0[28]; void *dw2_pffc; char dw2_prefix_1000[160]; void *dw2_p10a0; void *dw2_p10a4; void *dw2_p10a8; void *dw2_p10ac; void *dw2_p10b0; void *dw2_p10b4; void *dw2_p10b8; char dw2_prefix_10bc[4]; char dw2_a10c0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_10c0[128]; void *dw2_p1140[3]; char dw2_dw2_prefix_10c0_114c[4]; char dw2_a1150[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_10c0_1150[128]; char dw2_a11d0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_11d0[92]; void *dw2_p122c; char dw2_prefix_1230[28]; void *dw2_p124c; char dw2_prefix_1250[160]; void *dw2_p12f0; void *dw2_p12f4; void *dw2_p12f8; void *dw2_p12fc; void *dw2_p1300; void *dw2_p1304; void *dw2_p1308; char dw2_prefix_130c[4]; char dw2_a1310[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_1310[128]; void *dw2_p1390[3]; char dw2_dw2_prefix_1310_139c[4]; char dw2_a13a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_dw2_prefix_1310_13a0[128]; char dw2_a1420[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_1420[92]; void *dw2_p147c; char dw2_prefix_1480[28]; void *dw2_p149c; char dw2_prefix_14a0[60];
    GroupData *data;
} Army;
#else
typedef struct {
    char prefix[0x14dc];
    GroupData *data;
} Army;
#endif
extern Army *unit_group;
extern unsigned char field_wall_data[33][33];
extern void get_target_unit(const Vector *, const Vector *, Vector *, unsigned char,
                            unsigned short *, unsigned short *, unsigned char, int);
extern int fptosi(float);
extern int CollisionDetectUnitLine(const float *, const float *, int);
extern int CollisionDetectCobjUnit(const Vector *, const Vector *);
extern int get_direction(float *, const float *, const float *);
extern void shift_move_90_same_dir(Unit *);
static __inline__ float WrappedAbs(float x){float wrapped;if(x>3.1415927410125732f)wrapped=x-6.2831854820251465f;else if(x<=-3.1415927410125732f)wrapped=x+6.2831854820251465f;else wrapped=x;return sdk_abs(wrapped);}
void move_to_target_org(Unit *unit,const Vector *destination,unsigned char destinationId) {
 Vector target;
 unsigned char cell[2];
 Vector difference,probe;
 float angle;
 int mode,canMove;Vector *position;
 if (unit->category == 5) mode = 4;
 else mode = unit_group[DW2_SLOT(unit->army)].data->appear == 3 ? 4 : 0;
 get_target_unit(&unit->position, destination, &target, unit->moveMode,
                 &unit->targetIndex, unit->targetHistory, destinationId, mode);
 position=&unit->position;
 canMove=1;
 if(unit->weapon==4 && (*unit->status&0x08000000)){
  cell[0]=fptosi(destination->v[0])/5000;
  cell[1]=fptosi(destination->v[2])/5000;
  if ((field_wall_data[cell[0] * 2 + 1][cell[1] * 2 + 1] & 0x40) ||
      (CollisionDetectUnitLine(position->v, target.v, 0) & 8)) {
   unit->state|=0x8020;unit->moveX=0;unit->moveZ=0;canMove=0;
  }
 }
 if(canMove){
  float length;
  float currentX,currentZ,ax,az;
  float px=unit->position.v[0],pz=unit->position.v[2];
  difference.v[0]=target.v[0]-px;
  difference.v[2]=target.v[2]-pz;
  difference.v[1]=0;difference.v[3]=1;
  ax=sdk_abs(difference.v[0]);az=sdk_abs(difference.v[2]);
  /* Copy the block-local loads after the sdk_abs asm statements (a full scheduling barrier): px/pz stay local (f4/f3 by
     local-alloc) and the long-lived copies inherit those registers by preference. */
  currentZ=pz;currentX=px;
  if(ax<az)length=ax+az-ax*0.5f;else length=ax+az-az*0.5f;
  if(length==0.0f){probe.v[0]=currentX;probe.v[2]=currentZ;}
  else{
   float distance=200.0f;
   if(*unit->status&0x100)distance=300.0f;
   probe.v[0]=ee_div_s(difference.v[0]*distance,length)+currentX;
   probe.v[2]=ee_div_s(difference.v[2]*distance,length)+currentZ;
  }
  if(CollisionDetectCobjUnit(position,&probe)){
   unit->state|=0x4000;shift_move_90_same_dir(unit);
  }else{
   const float *targetPosition=target.v;
   if(get_direction(&angle,position->v,targetPosition))angle=0;
   else{angle-=unit->desiredHeading;angle=WrappedAbs(angle);}
   if(angle<1.5707963705062866f || !(*unit->status&0x80)){
    unit->moveX=fptosi(targetPosition[0]-unit->position.v[0]);
    unit->moveZ=fptosi(targetPosition[2]-unit->position.v[2]);
   }
  }
 }
}
