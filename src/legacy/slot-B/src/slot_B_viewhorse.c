extern unsigned int gGameMode;extern float PROJECTION,Fog_inf[6],GsVCMATRIX[4][4];extern void sceVu0ApplyMatrix(float*,float(*)[4],float*);extern int fptosi(float);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_unit_view.h"
int bInViewVolumeHorse(float *input)
{
    float p[4] = { input[0], input[1], input[2], 1.0f };
    float near = (gGameMode & 0x12) == 2 ? 96.0f : 196.0f;
    float x = PROJECTION * 0.4375f, y;
    sceVu0ApplyMatrix(p, GsVCMATRIX, p);
    if (p[3] < near + 256.0f) x = p[3];
    else if (p[3] < near + 512.0f) x = p[3] + x * 0.4f;
    else x = dw2_unit_x(p[3], PROJECTION, 1);
    y = dw2_unit_y(p[3], PROJECTION, 1);
    if (p[2] > near && p[2] < Fog_inf[3] && p[0] < x && p[0] > -x && p[1] < y && p[1] > -y)
        return (fptosi(p[2] - near) >> 6) + 1;
    return 0;
}
#else
int bInViewVolumeHorse(float*input){float p[4],near=196.0f,x,y;if((gGameMode&0x12)==2)near=96.0f;p[0]=input[0];p[1]=input[1];p[2]=input[2];p[3]=1.0f;sceVu0ApplyMatrix(p,GsVCMATRIX,p);x=PROJECTION*0.4375f;if(p[3]<near+256.0f)x=0.0f;else if(p[3]<near+512.0f)x*=0.4f;y=p[3]+PROJECTION*0.6875f;x+=p[3];if(p[2]>near&&p[2]<Fog_inf[3]&&p[0]<x&&p[0]>-x&&p[1]<y&&p[1]>-y)return (fptosi(p[2]-near)>>6)+1;return 0;}
#endif
