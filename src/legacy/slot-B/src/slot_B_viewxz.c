extern unsigned int gGameMode;extern float PROJECTION,Fog_inf[6],GsVCMATRIX[4][4];extern void sceVu0ApplyMatrix(float*,float(*)[4],float*);extern int fptosi(float);extern float get_height2(float*,float*,float*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_unit_view.h"
int bInViewVolumeXZ(float *input)
{
    float p[4], in[4] = { input[0], input[1], input[2], 1.0f }, a[4], b[4];
    float near = (gGameMode & 0x12) == 2 ? 96.0f : 196.0f;
    float x, y;
    sceVu0ApplyMatrix(p, GsVCMATRIX, in);
    x = dw2_unit_x(p[3], PROJECTION, 0);
    y = dw2_unit_y(p[3], PROJECTION, 0);
    if (!(p[2] > near && p[2] < Fog_inf[3] && p[0] < x && p[0] > -x)) return 0;
    in[1] = get_height2(input, a, b, 0);
    sceVu0ApplyMatrix(p, GsVCMATRIX, in);
    if (dw2_full_crowd()) {
        /* The initial height may be stale. Compare the grounded point
           against its own depth, just as CheckDispUnit will next tick. */
        x = dw2_unit_x(p[3], PROJECTION, 0);
        y = dw2_unit_y(p[3], PROJECTION, 0);
        if (!(p[2] > near && p[2] < Fog_inf[3] && p[0] < x && p[0] > -x)) return 0;
    }
    if (p[1] < y && p[1] > -y) return (fptosi(p[2] - near) >> 6) + 1;
    return 0;
}
#else
int bInViewVolumeXZ(float*input){float p[4],in[4],a[4],b[4],near,x,y;int result;if((gGameMode&0x12)==2)near=96.0f;else near=196.0f;in[0]=input[0];in[1]=input[1];in[2]=input[2];in[3]=1.0f;result=0;sceVu0ApplyMatrix(p,GsVCMATRIX,in);y=p[3]+PROJECTION*0.6875f;x=p[3]+PROJECTION*0.4375f;if(p[2]>near&&p[2]<Fog_inf[3]&&p[0]<x&&p[0]>-x){in[1]=get_height2(input,a,b,0);sceVu0ApplyMatrix(p,GsVCMATRIX,in);if(p[1]<y&&p[1]>-y)result=(fptosi(p[2]-near)>>6)+1;}return result;}
#endif
