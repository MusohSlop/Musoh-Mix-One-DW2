#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
/* EU kc layout: US offset -> EU offset (window/seat +0x21c00, after sprites +0x25800,
   fades/sp_anim +0x25f80, after sp_anim +0x2f580) */
#define KCO(o) ((o)>=0x375a0?(o)+0x2f580:(o)>=0x2caf8?(o)+0x25f80:(o)>=0x2c268?(o)+0x25800:(o)+0x21c00)
#else
#define KCO(o) (o)
#endif
typedef unsigned long long U64;
typedef struct Seat{int active,frame,index,color;}Seat;
typedef struct Fade{int active,mode,start,end,clear,pad[3],time,counter;}Fade;
typedef struct State{unsigned char pad[KCO(0x27228)];Seat seats[4];unsigned char pad2[KCO(0x2c268)-KCO(0x27268)];int used[4];unsigned char pad3[KCO(0x2caf8)-KCO(0x2c278)];int enabled;Fade fade[4];}State;
typedef struct Packet{unsigned char pad[0x20];U64 block[3][14];}Packet;
extern State kc;extern int seat_rgb[16][3],seat_rgb2[16][3];extern Packet*SeatspSelect(int,int);extern int Kajyuu(int,int,int,int);
static __inline__ U64 color(U64 r,U64 b,U64 g,U64 a){return (U64)r|((U64)g<<8)|((U64)b<<16)|((U64)a<<24)|0x100000000ULL;}
void KPutsSeatControlCaution(int id,int mode){Fade*p=&kc.fade[id];if(kc.enabled&&p->active&&kc.seats[id].active){Packet*packet=SeatspSelect(1,id);U64*v[3];int r,g,b,t,total,elapsed;v[0]=packet->block[0];v[1]=packet->block[1];v[2]=packet->block[2];r=seat_rgb[kc.seats[id].color][0];g=seat_rgb[kc.seats[id].color][1];b=seat_rgb[kc.seats[id].color][2];total=p->time;elapsed=p->counter;if(elapsed<total)t=elapsed;else t=total-(elapsed-total);switch(mode){case 2:{int r2,g2,b2;U64 c,a;r2=seat_rgb2[p->start][0];g2=seat_rgb2[p->start][1];b2=seat_rgb2[p->start][2];r=Kajyuu(r,p->time-t,r2,t);g=Kajyuu(g,p->time-t,g2,t);b=Kajyuu(b,p->time-t,b2,t);c=color(r,b,g,0);a=color(r,b,g,48);v[0][1]=c;v[0][3]=c;v[0][5]=a;v[0][7]=a;v[1][1]=a;v[1][3]=a;v[1][5]=a;v[1][7]=a;v[2][1]=a;v[2][3]=a;v[2][5]=c;v[2][7]=c;break;}case 3:{U64 c=color(r,b,g,48);v[0][5]=c;v[0][7]=c;v[1][1]=c;v[1][3]=c;v[1][5]=c;v[1][7]=c;v[2][1]=c;v[2][3]=c;p->active=0;break;}}p->counter=(p->counter+1)%(p->time*2);}}
#else
typedef unsigned long long U64;
typedef struct Seat{int active,frame,index,color;}Seat;
typedef struct Fade{int active,mode,start,end,clear,pad[3],time,counter;}Fade;
typedef struct State{unsigned char pad[0x12e40];Seat seats[4];unsigned char pad2[0x2800];int used[4];unsigned char pad3[0x1f90];int enabled;Fade fade[4];}State;
typedef struct Packet{unsigned char pad[0x20];U64 block[3][14];}Packet;
extern State kc;extern int seat_rgb[16][3],seat_rgb2[16][3];extern Packet*SeatspSelect(int,int);extern int Kajyuu(int,int,int,int);
static __inline__ U64 color(U64 r,U64 b,U64 g,U64 a){return (U64)r|((U64)g<<8)|((U64)b<<16)|((U64)a<<24)|0x100000000ULL;}
void KPutsSeatControlCaution(int id,int mode){Fade*p=&kc.fade[id];if(kc.enabled&&p->active&&kc.seats[id].active){Packet*packet=SeatspSelect(1,id);U64*v[3];int r,g,b,t,total,elapsed;v[0]=packet->block[0];v[1]=packet->block[1];v[2]=packet->block[2];r=seat_rgb[kc.seats[id].color][0];g=seat_rgb[kc.seats[id].color][1];b=seat_rgb[kc.seats[id].color][2];total=p->time;elapsed=p->counter;if(elapsed<total)t=elapsed;else t=total-(elapsed-total);switch(mode){case 2:{int r2,g2,b2;U64 c,a;r2=seat_rgb2[p->start][0];g2=seat_rgb2[p->start][1];b2=seat_rgb2[p->start][2];r=Kajyuu(r,p->time-t,r2,t);g=Kajyuu(g,p->time-t,g2,t);b=Kajyuu(b,p->time-t,b2,t);c=color(r,b,g,0);a=color(r,b,g,48);v[0][1]=c;v[0][3]=c;v[0][5]=a;v[0][7]=a;v[1][1]=a;v[1][3]=a;v[1][5]=a;v[1][7]=a;v[2][1]=a;v[2][3]=a;v[2][5]=c;v[2][7]=c;break;}case 3:{U64 c=color(r,b,g,48);v[0][5]=c;v[0][7]=c;v[1][1]=c;v[1][3]=c;v[1][5]=c;v[1][7]=c;v[2][1]=c;v[2][3]=c;p->active=0;break;}}p->counter=(p->counter+1)%(p->time*2);}}
#endif
