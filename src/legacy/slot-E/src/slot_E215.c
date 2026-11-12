typedef struct {char pad[592];float brightness;} Environment;
typedef struct {char pad[510];unsigned short intensity;} Sheet;
extern Sheet *_psSheetObj;
extern unsigned char _byStgEfctSEID;
extern void *memset(void*,int,unsigned);
extern void msSeOnIdEnv(int,int,int,int,unsigned char),msSeModifyIdEnv(int,unsigned char,int,unsigned char),incdec_light_cof(int,float*);
extern int rand(void);
static inline float random_amount(float scale) {return rand()*scale*0.0000000004656612873077392578125f;}
void _UpDateFireEnv(Environment *env,float amount) {
 float color[4];
 memset(color,0,sizeof(color));
 if(_byStgEfctSEID==255) {
  _byStgEfctSEID=10;
  msSeOnIdEnv(0,10,127,64,10);
  msSeOnIdEnv(0,_byStgEfctSEID+1,127,64,_byStgEfctSEID+1);
 } else {
  unsigned char volume=_psSheetObj->intensity*127/60;
  msSeModifyIdEnv(0,volume,64,_byStgEfctSEID);
  msSeModifyIdEnv(0,volume,64,_byStgEfctSEID+1);
 }
 if(env->brightness < rand()*0.0000000004656612873077392578125f)
  env->brightness+=random_amount(0.05f);
 else env->brightness-=random_amount(0.05f);
 amount*=env->brightness+0.5f;
 color[0]=amount;
 incdec_light_cof(15,color);
}
