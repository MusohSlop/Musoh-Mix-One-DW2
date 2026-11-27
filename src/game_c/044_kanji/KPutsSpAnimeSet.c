#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_ANIM 0x52b20
#define KC_SPRITES 1024
#else
#define KC_ANIM 0x2cba0
#define KC_SPRITES 544
#endif
typedef struct Anim{int active,mode,x0,x1,y0,y1,pad[2],time,counter;}Anim;
typedef struct State{unsigned char pad[KC_ANIM];Anim anim[KC_SPRITES][2];}State;
typedef struct Packet{unsigned char pad[0x20];unsigned short vertex[56];}Packet;
extern State kc;extern Packet*KspbufSelect(int,unsigned int);
void KPutsSpAnimeSet(unsigned int id,unsigned int mode,int time,int a,int b,int c,int d){Anim*p;unsigned short*v;switch(mode){case 0:break;case 1:{int x,y;v=KspbufSelect(1,id)->vertex;p=&kc.anim[id][0];x=v[16]>>4;y=v[28]>>4;p->active=1;p->mode=mode;p->x0=x+640;p->x1=x;p->y0=y+640;p->y1=y;p->time=time;p->counter=0;v[16]=p->x0<<4;v[28]=p->y0<<4;v[40]=p->x0<<4;v[52]=p->y0<<4;break;}case 2:{int x,y;v=KspbufSelect(1,id)->vertex;p=&kc.anim[id][0];x=v[16]>>4;y=v[28]>>4;p->active=1;p->mode=mode;p->x0=x;p->x1=x-1280;p->y0=y;p->y1=y-1280;p->time=time;p->counter=0;v[16]=p->x0<<4;v[28]=p->y0<<4;v[40]=p->x0<<4;v[52]=p->y0<<4;break;}case 4:p=&kc.anim[id][1];p->active=1;p->mode=mode;p->time=0;p->counter=0;break;case 5:p=&kc.anim[id][1];if(p->active==1&&p->mode==4)p->mode=mode;break;case 7:p=&kc.anim[id][0];if(p->active==1&&p->mode==6)p->active=0;break;case 8:case 9:KspbufSelect(1,id);p=&kc.anim[id][1];p->active=1;p->mode=mode;p->time=time;p->counter=0;break;case 10:KspbufSelect(1,id);p=&kc.anim[id][0];p->active=1;p->mode=mode;p->x0=a;p->x1=b;p->y0=c;p->time=time;p->counter=0;break;case 11:case 12:KspbufSelect(1,id);p=&kc.anim[id][1];p->active=1;p->mode=mode;p->time=time;p->counter=0;break;case 13:KspbufSelect(1,id);p=&kc.anim[id][1];p->active=1;p->mode=mode;p->x0=a;p->x1=b;p->y0=c;p->y1=d;p->time=time;p->counter=0;break;case 14:v=KspbufSelect(1,id)->vertex;p=&kc.anim[id][1];p->active=1;p->mode=mode;p->x0=(v[12]>>4)+1;p->x1=v[24]>>4;p->y0=(v[16]>>4)+1;p->y1=v[28]>>4;p->time=time;p->counter=0;break;}}
#else
typedef struct Anim{int active,mode,x0,x1,y0,y1,pad[2],time,counter;}Anim;
typedef struct State{unsigned char pad[0x176c8];Anim anim[256][2];}State;
typedef struct Packet{unsigned char pad[0x20];unsigned short vertex[56];}Packet;
extern State kc;extern Packet*KspbufSelect(int,unsigned int);
void KPutsSpAnimeSet(unsigned int id,unsigned int mode,int time,int a,int b,int c,int d){Anim*p;unsigned short*v;switch(mode){case 0:break;case 1:{int x,y;v=KspbufSelect(1,id)->vertex;p=&kc.anim[id][0];x=v[16]>>4;y=v[28]>>4;p->active=1;p->mode=mode;p->x0=x+640;p->x1=x;p->y0=y+640;p->y1=y;p->time=time;p->counter=0;v[16]=p->x0<<4;v[28]=p->y0<<4;v[40]=p->x0<<4;v[52]=p->y0<<4;break;}case 2:{int x,y;v=KspbufSelect(1,id)->vertex;p=&kc.anim[id][0];x=v[16]>>4;y=v[28]>>4;p->active=1;p->mode=mode;p->x0=x;p->x1=x-1280;p->y0=y;p->y1=y-1280;p->time=time;p->counter=0;v[16]=p->x0<<4;v[28]=p->y0<<4;v[40]=p->x0<<4;v[52]=p->y0<<4;break;}case 4:p=&kc.anim[id][1];p->active=1;p->mode=mode;p->time=0;p->counter=0;break;case 5:p=&kc.anim[id][1];if(p->active==1&&p->mode==4)p->mode=mode;break;case 7:p=&kc.anim[id][0];if(p->active==1&&p->mode==6)p->active=0;break;case 8:case 9:KspbufSelect(1,id);p=&kc.anim[id][1];p->active=1;p->mode=mode;p->time=time;p->counter=0;break;case 10:KspbufSelect(1,id);p=&kc.anim[id][0];p->active=1;p->mode=mode;p->x0=a;p->x1=b;p->y0=c;p->time=time;p->counter=0;break;case 11:case 12:KspbufSelect(1,id);p=&kc.anim[id][1];p->active=1;p->mode=mode;p->time=time;p->counter=0;break;case 13:KspbufSelect(1,id);p=&kc.anim[id][1];p->active=1;p->mode=mode;p->x0=a;p->x1=b;p->y0=c;p->y1=d;p->time=time;p->counter=0;break;case 14:v=KspbufSelect(1,id)->vertex;p=&kc.anim[id][1];p->active=1;p->mode=mode;p->x0=(v[12]>>4)+1;p->x1=v[24]>>4;p->y0=(v[16]>>4)+1;p->y1=v[28]>>4;p->time=time;p->counter=0;break;}}
#endif
