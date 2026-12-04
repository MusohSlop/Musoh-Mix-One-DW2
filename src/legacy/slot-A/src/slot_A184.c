#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
typedef unsigned long long u64;typedef union {u64 l[2];unsigned int w[4];float f[4];} Quad;
typedef struct Link {void*object;unsigned type;struct Link*next;float value;} Link;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char maindata[];extern Quad*sceVif1PkReserve(void*,int);extern void draw_general_object_one(void*,void*,int),draw_water_object_one(void*,void*,int),draw_vertex_anim_object_one(void*,void*),init_env_packet(void*,void*,int,int);
#else
extern unsigned char maindata[];extern Quad*sceVif1PkReserve(void*,int);extern void draw_general_object_one(void*,void*,int),draw_water_object_one(void*,void*,int),draw_vertex_anim_object_one(void*,void*),init_env_packet(void*,int,int,int);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the register writes handed to the natives (port/src/native_stage.c, dw2_native_gs: the pairs from quadword 3;
   no VIF code, no GIF tag) */
extern int dw2_native_gs(void*,int);
void draw_stage_by_link_object_main(void*packet,Link*link,int mode){int water=0,general=0;while(link){if(link->type<6){if(!general&&mode){Quad*p=d2_reserve(packet,28);p[3].l[0]=0x8000000044ULL;p[3].l[1]=67;p[4].l[0]=0x51001;p[4].l[1]=72;p[5].l[0]=0;p[5].l[1]=69;dw2_native_gs(p,3);}draw_general_object_one(packet,link->object,link->type-3);general++;}else if(link->type==6){if(!water){Quad*p=d2_reserve(packet,76);if((maindata[16017]==5&&!mode)||mode){init_env_packet(p,0,1,0);p[9].f[0]=link->value;}else init_env_packet(p,0,0,0);}draw_water_object_one(packet,link->object,mode);water++;}else if(link->type==7)draw_vertex_anim_object_one(packet,link->object);link=link->next;}}
#else
void draw_stage_by_link_object_main(void*packet,Link*link,int mode){int water=0,general=0;while(link){if(link->type<6){if(!general&&mode){Quad*p=sceVif1PkReserve(packet,28);p->l[0]=0;p->l[1]=0;p->w[0]=0x10000006;p++;p->l[0]=0;p->l[1]=0;p->w[3]=0x6c048000;p++;p->l[0]=0x1000000000008003ULL;p->l[1]=14;p++;p->l[0]=0x8000000044ULL;p->l[1]=67;p++;p->l[0]=0x51001;p->l[1]=72;p++;p->l[0]=0;p->l[1]=69;p++;p->l[0]=0;p->l[1]=0;p->w[0]=0x14000408;}draw_general_object_one(packet,link->object,link->type-3);general++;}else if(link->type==6){if(!water){Quad*p=sceVif1PkReserve(packet,76);if((maindata[16017]==5&&!mode)||mode){init_env_packet(p,0,1,0);p[9].f[0]=link->value;}else init_env_packet(p,0,0,0);}draw_water_object_one(packet,link->object,mode);water++;}else if(link->type==7)draw_vertex_anim_object_one(packet,link->object);link=link->next;}}
#endif
