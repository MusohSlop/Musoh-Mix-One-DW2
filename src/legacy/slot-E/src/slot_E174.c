#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[0x244];float near_range,far_range;} Environment;
#else
typedef struct {char pad[596];float near_range,far_range;} Environment;
#endif
typedef struct {char pad[16017];unsigned char stage;} MainData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_10[494];unsigned short intensity;} Sheet;
#else
typedef struct {char pad[510];unsigned short intensity;} Sheet;
#endif
extern MainData maindata;
extern Sheet *_psSheetObj;
extern unsigned char _byStgEfctSEID;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void*,int,__SIZE_TYPE__);
#else
extern void *memset(void*,int,unsigned);
#endif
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
