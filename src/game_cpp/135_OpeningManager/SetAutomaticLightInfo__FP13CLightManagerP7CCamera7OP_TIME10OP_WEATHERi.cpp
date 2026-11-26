/* OpeningManager.cpp: stage/weather light presets and camera fog projection. */
#pragma interface
extern "C" void Unit__7CVector(void*),__aml__7CVectorRC7CMatrix(void*,const void*),SetFogColor__2SRUcUcUc(unsigned char,unsigned char,unsigned char);
extern "C" int _16_GLOBAL_$N$g_pad$nSceneTime,_16_GLOBAL_$N$g_pad$nSceneWeather;
struct CVector {
 float x, y, z, w;
 CVector() { Unit__7CVector(this); }
 CVector(float a, float b, float c) : x(a), y(b), z(c), w(1) {}
 const float &operator[](int i) const { return (&x)[i]; }
 void Set(float a, float b, float c) { x = a; y = b; z = c; }
} __attribute__((aligned(16)));
/* Element access goes through an inline that returns a reference: the original forms each element address in a register. */
inline CVector &At(CVector *vectors, int i) { return vectors[i]; }
struct CLightManager {
 float direction[3][4], point[3][4];
 CVector color[3];
 float ambient[4];
 void SetParallelLight(int i, const CVector &dir, const CVector &col) {
  direction[0][i] = -dir[0];
  direction[1][i] = -dir[1];
  direction[2][i] = -dir[2];
  At(color, i).Set(col[0], col[1], col[2]);
 }
 void SetAmbient(const CVector &v) { ambient[0] = v[0]; ambient[1] = v[1]; ambient[2] = v[2]; }
};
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
 CVector direction[3], color[3], ambient;
 unsigned char rgb[3];
 int density = 70;
 if(stage==7){if(time==1){At(direction,0).Set(.9f,.42f,-.11f);At(color,0).Set(.7f,.4f,0);At(color,1).Set(0,0,0);At(color,2).Set(0,0,0);ambient.Set(.16f,.05f,.05f);rgb[0]=239;rgb[1]=8;rgb[2]=15;density=42;}else{At(direction,0).Set(.19f,.86f,-.47f);At(color,0).Set(.5f,.5f,.5f);At(color,1).Set(0,0,0);At(color,2).Set(0,0,0);ambient.Set(.2f,.2f,.2f);rgb[0]=128;rgb[1]=128;rgb[2]=128;}}
 else if(stage==3){At(direction,0).Set(-.25f,.7f,-.65f);At(color,0).Set(.6f,.6f,.6f);At(color,1).Set(0,0,0);At(color,2).Set(0,0,0);ambient.Set(.2f,.2f,.2f);rgb[0]=128;rgb[1]=128;rgb[2]=128;}
 else if(stage==6||stage==9){At(direction,0).Set(1,0,0);At(direction,1).Set(-1,0,0);At(color,0).Set(.7f,.7f,.7f);At(color,1).Set(.2f,.2f,.2f);At(color,2).Set(0,0,0);ambient.Set(.15f,.15f,.15f);rgb[0]=128;rgb[1]=128;rgb[2]=128;}
 else if(weather==0){switch(time){
 case 0:At(direction,0).Set(.5f,.7f,-.5f);At(color,0).Set(.7f,.7f,.7f);At(color,1).Set(0,0,0);At(color,2).Set(0,0,0);ambient.Set(.15f,.15f,.15f);rgb[0]=128;rgb[1]=128;rgb[2]=128;break;
 case 1:At(direction,0).Set(.4f,.4f,.8f);At(color,0).Set(.7f,.4f,.3f);At(color,1).Set(0,0,0);At(color,2).Set(0,0,0);ambient.Set(.15f,.05f,.03f);rgb[0]=128;rgb[1]=128;rgb[2]=128;break;
 case 2:At(direction,0).Set(.4f,.4f,.8f);At(direction,1).Set(.4f,.4f,-.8f);At(color,0).Set(.4f,.25f,.2f);At(color,1).Set(.15f,.15f,.15f);At(color,2).Set(0,0,0);ambient.Set(.05f,.05f,.05f);rgb[0]=128;rgb[1]=128;rgb[2]=128;break;
 case 3:At(direction,0).Set(.4f,-.8f,-.4f);At(direction,1).Set(.4f,-.8f,.4f);At(direction,2).Set(.4f,.8f,.4f);At(color,0).Set(.2f,.2f,.2f);At(color,1).Set(.2f,.2f,.2f);At(color,2).Set(.1f,.1f,.1f);ambient.Set(.05f,.05f,.05f);rgb[0]=0;rgb[1]=20;rgb[2]=60;density=80;break;
 }}else if(weather==1){switch(time){
 case 0:At(direction,0).Set(.5f,.7f,-.5f);At(direction,1).Set(.5f,.7f,.5f);At(color,0).Set(.33f,.33f,.33f);At(color,1).Set(.33f,.33f,.33f);At(color,2).Set(0,0,0);ambient.Set(.1f,.1f,.1f);rgb[0]=128;rgb[1]=128;rgb[2]=128;density=160;break;
 case 1:At(direction,0).Set(.4f,.4f,.8f);At(direction,1).Set(.4f,.4f,-.8f);At(color,0).Set(.2f,.15f,.1f);At(color,1).Set(.15f,.15f,.15f);At(color,2).Set(0,0,0);ambient.Set(.1f,.05f,.03f);rgb[0]=128;rgb[1]=100;rgb[2]=90;density=160;break;
 case 2:At(direction,0).Set(.4f,.4f,.8f);At(direction,1).Set(.4f,.4f,-.8f);At(color,0).Set(.33f,.33f,.33f);At(color,1).Set(.15f,.15f,.15f);At(color,2).Set(0,0,0);ambient.Set(.05f,.05f,.05f);rgb[0]=0;rgb[1]=0;rgb[2]=0;density=160;break;
 case 3:At(direction,0).Set(.4f,-.8f,-.4f);At(direction,1).Set(.4f,-.8f,.4f);At(direction,2).Set(.4f,.8f,.4f);At(color,0).Set(.2f,.2f,.2f);At(color,1).Set(.2f,.2f,.2f);At(color,2).Set(.1f,.1f,.1f);ambient.Set(.05f,.05f,.05f);rgb[0]=0;rgb[1]=20;rgb[2]=60;density=80;break;
 }}
 for (int i = 0; i < 3; i++) m->SetParallelLight(i, direction[i], color[i]);
 m->SetAmbient(ambient);
 c->SetFog(800,15000,density);
 SetFogColor__2SRUcUcUc(rgb[0],rgb[1],rgb[2]);
 _16_GLOBAL_$N$g_pad$nSceneTime=time;
 _16_GLOBAL_$N$g_pad$nSceneWeather=weather;
}
