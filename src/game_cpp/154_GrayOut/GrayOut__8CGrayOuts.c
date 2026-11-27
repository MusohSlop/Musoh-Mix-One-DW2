#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define FR(n) ((n) * 5 / 6) /* Europe: 50 Hz frame counts */
#else
#define FR(n) (n)
#endif
#if DW2_REGION >= DW2_REGION_EU
#define GRAY_STEP 3 /* Europe: colour step per 50 Hz frame */
#else
#define GRAY_STEP 2
#endif
typedef unsigned char u8;
typedef struct {unsigned long long data[12];} LoadImage;
extern void sceGsSetDefLoadImage(LoadImage*,short,short,short,short,short,short,short),FlushCache(int),sceGsExecLoadImage(LoadImage*,void*);
extern int sceGsSyncPath(int,int);
typedef struct {int width,height,count,maximum;u8*pixels;} Gray;
static inline int Advance(Gray*s){return ++s->count;}
void GrayOut__8CGrayOuts(Gray*s,short base){LoadImage image;if(s->pixels){u8*p=s->pixels;int i;for(i=0;i<s->width*s->height;i++,p+=4){unsigned r=p[0],g=p[1],b;if(r!=g){r=r<g?r+GRAY_STEP:r-GRAY_STEP;p[0]=r;}b=p[2];if(b!=g){b=b<g?b+GRAY_STEP:b-GRAY_STEP;p[2]=b;}}sceGsSetDefLoadImage(&image,base,s->width/64,0,0,0,s->width,200);FlushCache(0);sceGsExecLoadImage(&image,s->pixels);sceGsSyncPath(0,0);sceGsSetDefLoadImage(&image,base,s->width/64,0,0,200,s->width,s->height-200);FlushCache(0);sceGsExecLoadImage(&image,s->pixels+s->width*800);sceGsSyncPath(0,0);{if(Advance(s)==s->maximum){s->count=-1;s->maximum=FR(70);}}}}
