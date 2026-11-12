typedef struct {char pad[596];float near_range,far_range;} Environment;
typedef struct {char pad[16017];unsigned char stage;} MainData;
typedef struct {char pad[510];unsigned short intensity;} Sheet;
extern MainData maindata;
extern Sheet *_psSheetObj;
extern unsigned char _byStgEfctSEID;
extern void *memset(void*,int,unsigned);
extern void set_sight_stage_range(float,float),incdec_light_cof(int,float*);
extern void msSeOnIdEnv(int,int,int,int,int),msSeModifyIdEnv(int,unsigned char,int,int);
void _UpDateRainEnv(Environment *env,float amount) {
 float color[4];
 memset(color,0,sizeof(color));
 set_sight_stage_range(env->near_range-(env->near_range-2000.0f)*amount,env->far_range-(env->far_range-4000.0f)*amount);
 switch(maindata.stage) {
 case 5:
  color[0]=color[1]=color[2]=amount*-0.125f;
  incdec_light_cof(6,color);
  color[0]=amount*-0.625f;color[1]=amount*-0.4375f;color[2]=amount*-0.25f;
  incdec_light_cof(8,color);break;
 case 6:
  color[0]=color[1]=color[2]=amount*-0.0625f;
  incdec_light_cof(6,color);
  color[0]=color[1]=color[2]=amount*-0.75f;
  incdec_light_cof(8,color);break;
 }
 if(_byStgEfctSEID==255) {
  switch(maindata.stage) {
  case 5:_byStgEfctSEID=7;msSeOnIdEnv(0,7,127,64,7);break;
  case 6:_byStgEfctSEID=6;msSeOnIdEnv(0,6,111,64,6);break;
  }
 }else {
  switch(maindata.stage) {
  case 5:msSeModifyIdEnv(0,(unsigned char)(_psSheetObj->intensity*127/300),64,_byStgEfctSEID);break;
  case 6:msSeModifyIdEnv(0,(unsigned char)(_psSheetObj->intensity*111/300),64,_byStgEfctSEID);break;
  }
 }
}
