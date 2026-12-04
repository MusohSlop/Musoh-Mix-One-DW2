#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
typedef struct {char pad[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[0x240];float brightness;} Environment;
#else
typedef struct {char pad[592];float brightness;} Environment;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_10[494];unsigned short intensity;} Sheet;
#else
typedef struct {char pad[510];unsigned short intensity;} Sheet;
#endif
extern Sheet *_psSheetObj;
extern unsigned char _byStgEfctSEID;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void*,int,__SIZE_TYPE__);
#else
extern void *memset(void*,int,unsigned);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void msSeOnIdEnv(int,int,int,int,unsigned char),msSeModifyIdEnv(int,unsigned char,unsigned char,unsigned int),incdec_light_cof(int,float*);
#define msSeModifyIdEnv(a,b,c,d) (msSeModifyIdEnv)(a,b,c,(unsigned char)(d))   /* PC: as defined; the caller passes a byte */
#else
extern void msSeOnIdEnv(int,int,int,int,unsigned char),msSeModifyIdEnv(int,unsigned char,int,unsigned char),incdec_light_cof(int,float*);
#endif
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
