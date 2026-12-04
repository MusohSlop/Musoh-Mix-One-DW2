#include "frame_parity.h"
#include "ee_macros.h"
#include "region.h"

/* Europe (PAL, 50 Hz): frame counts are x5/6. */
#if DW2_PAL
#define FR(n) ((n) * 5 / 6)
#else
#define FR(n) (n)
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 0x50 bytes, 16-aligned, as SetArrow2's view with its vectors (041_arrow.h) */
typedef struct __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 4))) ArrowMove {
#else
typedef struct ArrowMove {
#endif
    float velocity[4],position[4],previous[4];
    void *owner; int frame,attack;
    unsigned short active,reserved;
} ArrowMove;
extern ArrowMove gArrowBuf[];
extern unsigned char gArrowLW[];
extern int CollisionDetectFobj(float *,float *,float *,float *);
extern float get_height2(float *,float *,int *,int);
void MoveArrow(void)
{
    float hit[4] __attribute__((aligned(16)));
    float normal[4] __attribute__((aligned(16)));
    int surface;
    ArrowMove *arrow=gArrowBuf;
    int i;
    for(i=0;i<50;i++,arrow++) {
        float *p=arrow->position;
        if(arrow->active) {
            float x=p[0],y=p[1],z=p[2],w=p[3];
            arrow->previous[0]=x;
            arrow->previous[1]=y;
            arrow->previous[2]=z;
            arrow->previous[3]=w;
            ee_vadd_inplace_xyzw_wait(p,arrow->velocity);
            if(CollisionDetectFobj(hit,normal,arrow->previous,p)) {
                float hx=hit[0],hy=hit[1],hz=hit[2];
                arrow->frame=FR(240);
                arrow->velocity[0]=0.0f;
                arrow->velocity[1]=0.0f;
                arrow->velocity[2]=0.0f;
                arrow->velocity[3]=0.0f;
                p[0]=hx;p[1]=hy;p[2]=hz;
            } else if(get_height2(p,normal,&surface,0)<=p[1]) {
                arrow->active=0;
            }
            {
                float *translation=(float *)(((i<<6)+(DW2_FRAME_PARITY*0xfd0))+gArrowLW);
                float x=p[0],y=p[1],z=p[2];
                arrow->frame++;
                translation[20]=x;
                translation[21]=y;
                translation[22]=z;
            }
        }
    }
}
