#include "063_evefcty.h"
typedef struct Thunder {
 EffectVector position;
 float distance,height,flash,volume;
 int duration,delay,unknown,type,frame;
 unsigned char pad[12];
} Thunder;
typedef struct ThunderInfo {Thunder list[8];int idle,sound,thunder_sound;float timer;} ThunderInfo;
extern ThunderInfo _sThunderInfo;
extern int fptosi(float);
void _InitThunder(SplashSheet *sheet,Thunder *thunder,int big)
{
 EffectVector offset;
 float angle,value,sine,distance;
 thunder->type=big?3:4;
 thunder->height=(float)rand()*350.0f*4.656612873077392578125e-10f+50.0f;
 thunder->frame=0;
 if (thunder->type == 4) {
  float minimum = 100000.0f;
  thunder->distance = (float)rand() * minimum * 4.656612873077392578125e-10f + minimum;
 } else {
  float span = 97000.0f;
  float minimum = 3000.0f;
  thunder->distance = (float)rand() * span * 4.656612873077392578125e-10f + minimum;
 }
 {
  float turn = 6.2831854820251465f;
  float offset_angle = -3.1415927410125732f;
  angle = (float)rand() * turn;
  angle *= 4.656612873077392578125e-10f;
  angle += offset_angle;
 }
 sine=ee_vu0_sin(angle);
 distance=thunder->distance;
 offset.v[0]=distance*sine;
 offset.v[1]=0.0f;
 offset.v[2]=distance*ee_vu0_cos(angle);
 offset.v[3]=0.0f;
 ee_vadd_xyzw(&thunder->position,&sheet->position,&offset);
 _sThunderInfo.timer-=thunder->height;
 _sThunderInfo.idle=0;
 value=1.0f-(thunder->height-50.0f)/350.0f*(1.0f-(thunder->distance-3000.0f)/197000.0f);
 thunder->flash=1.0f-value*value*0.5f;
 thunder->flash=thunder->flash>offset.v[1]?thunder->flash:offset.v[1];
 thunder->flash=thunder->flash<1.0f?thunder->flash:1.0f;
 thunder->volume=thunder->flash;
 thunder->duration=15;
 thunder->delay=fptosi(thunder->distance/562.5f);
}
