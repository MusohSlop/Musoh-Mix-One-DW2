/* OpeningManager.cpp: stage/weather light presets and camera fog projection. */
#pragma interface
extern "C" void Unit__7CVector(void*),__aml__7CVectorRC7CMatrix(void*,const void*),SetFogColor__2SRUcUcUc(unsigned char,unsigned char,unsigned char);
extern "C" int _16_GLOBAL_$N$g_pad$nSceneTime,_16_GLOBAL_$N$g_pad$nSceneWeather;
struct CVector{float x,y,z,w;CVector(){Unit__7CVector(this);}CVector(float a,float b,float c):x(a),y(b),z(c),w(1){}void Set(float a,float b,float c){x=a;y=b;z=c;}} __attribute__((aligned(16)));
struct LightVector {
 float x, y, z, w;
 void Set(float a, float b, float c) { x = a; y = b; z = c; }
} __attribute__((aligned(16)));
struct CLightManager{float direction[3][4],point[3][4];CVector color[3];CVector ambient;};
struct CCamera {
 char gap[96];float projection[16];char gap2[284];
 float fogNear,fogFar,nearDistance,farDistance,density;
 void SetFog(float nearValue,float farValue,float densityValue) {
  CVector near(0,0,nearValue),far(0,0,farValue);
  __aml__7CVectorRC7CMatrix(&near,projection);
  __aml__7CVectorRC7CMatrix(&far,projection);
  float nearZ=near.z/near.w, farZ=far.z/far.w;
  fogNear=nearZ;
  fogFar=farZ;
  near.z=nearZ;
  far.z=farZ;
  farDistance=farValue;
  nearDistance=nearValue;
  density=densityValue/(far.z-near.z);
 }
};
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager*m,CCamera*c,int time,int weather,int stage){
 struct LightVectors { LightVector direction[3], color[3], ambient; } vectors;
 unsigned char rgb[3];
 for (int i = 0; i < 3; ++i) Unit__7CVector(&vectors.direction[i]);
 for (int i = 0; i < 3; ++i) Unit__7CVector(&vectors.color[i]);
 Unit__7CVector(&vectors.ambient);
 int density = 70;
 LightVector (&dir)[3] = vectors.direction;
 LightVector (&color)[3] = vectors.color;
 LightVector &ambient = vectors.ambient;
 if(stage==7){if(time==1){dir[0].Set(.9f,.42f,-.11f);color[0].Set(.7f,.4f,0);color[1].Set(0,0,0);color[2].Set(0,0,0);ambient.Set(.16f,.05f,.05f);rgb[0]=239;rgb[1]=8;rgb[2]=15;density=42;}else{dir[0].Set(.19f,.86f,-.47f);color[0].Set(.5f,.5f,.5f);color[1].Set(0,0,0);color[2].Set(0,0,0);ambient.Set(.2f,.2f,.2f);rgb[0]=128;rgb[1]=128;rgb[2]=128;}}
 else if(stage==3){dir[0].Set(-.25f,.7f,-.65f);color[0].Set(.6f,.6f,.6f);color[1].Set(0,0,0);color[2].Set(0,0,0);ambient.Set(.2f,.2f,.2f);rgb[0]=128;rgb[1]=128;rgb[2]=128;}
 else if(stage==6||stage==9){dir[0].Set(1,0,0);dir[1].Set(-1,0,0);color[0].Set(.7f,.7f,.7f);color[1].Set(.2f,.2f,.2f);color[2].Set(0,0,0);ambient.Set(.15f,.15f,.15f);rgb[0]=128;rgb[1]=128;rgb[2]=128;}
 else if(weather==0){switch(time){
 case 0:dir[0].Set(.5f,.7f,-.5f);color[0].Set(.7f,.7f,.7f);color[1].Set(0,0,0);color[2].Set(0,0,0);ambient.Set(.15f,.15f,.15f);rgb[0]=128;rgb[1]=128;rgb[2]=128;break;
 case 1:dir[0].Set(.4f,.4f,.8f);color[0].Set(.7f,.4f,.3f);color[1].Set(0,0,0);color[2].Set(0,0,0);ambient.Set(.15f,.05f,.03f);rgb[0]=128;rgb[1]=128;rgb[2]=128;break;
 case 2:dir[0].Set(.4f,.4f,.8f);dir[1].Set(.4f,.4f,-.8f);color[0].Set(.4f,.25f,.2f);color[1].Set(.15f,.15f,.15f);color[2].Set(0,0,0);ambient.Set(.05f,.05f,.05f);rgb[0]=128;rgb[1]=128;rgb[2]=128;break;
 case 3:goto night;
 }}else if(weather==1){switch(time){
 case 0:dir[0].Set(.5f,.7f,-.5f);dir[1].Set(.5f,.7f,.5f);color[0].Set(.33f,.33f,.33f);color[1].Set(.33f,.33f,.33f);color[2].Set(0,0,0);ambient.Set(.1f,.1f,.1f);rgb[0]=128;rgb[1]=128;rgb[2]=128;density=160;break;
 case 1:dir[0].Set(.4f,.4f,.8f);dir[1].Set(.4f,.4f,-.8f);color[0].Set(.2f,.15f,.1f);color[1].Set(.15f,.15f,.15f);color[2].Set(0,0,0);ambient.Set(.1f,.05f,.03f);rgb[0]=128;rgb[1]=100;rgb[2]=90;density=160;break;
 case 2:dir[0].Set(.4f,.4f,.8f);dir[1].Set(.4f,.4f,-.8f);color[0].Set(.33f,.33f,.33f);color[1].Set(.15f,.15f,.15f);color[2].Set(0,0,0);ambient.Set(.05f,.05f,.05f);rgb[0]=0;rgb[1]=0;rgb[2]=0;density=160;break;
 case 3:night:dir[0].Set(.4f,-.8f,-.4f);dir[1].Set(.4f,-.8f,.4f);dir[2].Set(.4f,.8f,.4f);color[0].Set(.2f,.2f,.2f);color[1].Set(.2f,.2f,.2f);color[2].Set(.1f,.1f,.1f);ambient.Set(.05f,.05f,.05f);rgb[0]=0;rgb[1]=20;rgb[2]=60;density=80;break;
 }}
 for (int i = 0; i < 3; ++i) {
  m->direction[0][i] = -vectors.direction[i].x;
  m->direction[1][i] = -vectors.direction[i].y;
  m->direction[2][i] = -vectors.direction[i].z;
  m->color[i].Set(vectors.color[i].x, vectors.color[i].y, vectors.color[i].z);
 }
 m->ambient.x = vectors.ambient.x; m->ambient.y = vectors.ambient.y; m->ambient.z = vectors.ambient.z;c->SetFog(800,15000,density);SetFogColor__2SRUcUcUc(rgb[0],rgb[1],rgb[2]);_16_GLOBAL_$N$g_pad$nSceneTime=time;_16_GLOBAL_$N$g_pad$nSceneWeather=weather;
}
