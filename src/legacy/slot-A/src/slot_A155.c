#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef struct {char pad[23];unsigned char kind;} Params;
typedef struct {char pad[128];float *matrices[2];} Poses;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the display model (021_frame.h RideInfo): its depth at 0x2170 on x86-64 */
typedef struct {char pad[8];Params*params;Poses*poses;char rest[__SIZEOF_POINTER__ == 8 ? 0x2170 - 24 : 8480];float size;} Model;
#else
typedef struct {char pad[8];Params*params;Poses*poses;char rest[8480];float size;} Model;
#endif
extern int rand(void);
extern void effect_smoke(float*,int,int,int,int,float),SetVibration(int,int,int);
void set_smoke_bound(Model*m,float height){float p[4] __attribute__((aligned(16)));unsigned char alpha=m->size<128.0f?48:96;float*pos=m->poses->matrices[(DW2_FRAME_PARITY)^1]+12;int i;p[0]=pos[0];p[1]=height;p[2]=pos[2];p[3]=1.0f;for(i=0;i<5;i++){p[0]=(rand()%10)*20.0f+(-100.0f)+pos[0];p[2]=(rand()%10)*20.0f+(-100.0f)+pos[2];effect_smoke(p,166,153,134,alpha,(rand()%10)+30.0f);}if(m->params->kind==0)SetVibration(1,15,255);}
