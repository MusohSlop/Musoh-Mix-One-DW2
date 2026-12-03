typedef unsigned char u8;
typedef unsigned int u32;
extern void*pMemAlign(int,unsigned int),*sec_read(int,int);
typedef struct {u32 kind;u32 a,b;u32 padding;} ModelChunk;
typedef struct {u32 a,b;void*data;u32 pad;} ModelItem;
typedef struct {unsigned long long prefix;ModelChunk*data;u32 count;ModelItem*items;u32 other;} Model;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the header's two words keep their offsets from the header (set_draw_model reads a with
   DW2_FILE_PTR, include/dw2_fileptr.h); the items are the model's own memory, sized by their type */
static __inline__ void setup_model(Model*m,ModelChunk*data){ModelChunk*p;ModelItem*out;u32 i;p=(ModelChunk*)((u8*)data+(int)data->b);m->count=p->kind;p++;m->items=pMemAlign(16,m->count*sizeof(ModelItem));for(out=m->items,i=0;i<m->count;i++,out++){out->a=p->kind;out->data=p+1;out->b=p->a;p=(ModelChunk*)((u8*)p+p->b*16);}}
#else
static __inline__ void setup_model(Model*m,ModelChunk*data){ModelChunk*p;ModelItem*out;u32 i;data->a+=(u32)data;data->b+=(u32)data;p=(ModelChunk*)data->b;m->count=p->kind;p++;m->items=pMemAlign(16,m->count*16);for(out=m->items,i=0;i<m->count;i++,out++){out->a=p->kind;out->data=p+1;out->b=p->a;p=(ModelChunk*)((u8*)p+p->b*16);}}
#endif
void init_model_data2(Model*m){setup_model(m,m->data);}
void init_model_data(Model*m,int*file){ModelChunk*data=sec_read(file[0],file[1]);m->data=data;setup_model(m,data);m->prefix=0;m->other=0;}
extern int gMotionTable[25];extern u8 gMotionData[384];extern void init_motion_data2(void*,int),init_event_motion(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int ViewDebFlag;extern void ChaseOfView(float *,float *,float,float,float,float);   /* as defined */
#else
extern int ViewDebFlag;extern void ChaseOfView(float,float,float,float);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void ChargeOfView_Target(float *target,float *dir){if(ViewDebFlag==0)ChaseOfView(target,dir,-220.0f,500.0f,700.0f,12.0f);}   /* PC: the target and direction its caller passes, which ChaseOfView reads (the EE left them in $a0, $a1) */
#else
void ChargeOfView_Target(void){if(ViewDebFlag==0)ChaseOfView(-220.0f,500.0f,700.0f,12.0f);}
#endif
extern unsigned short g_aPadData[34];extern unsigned long long pad_data,pad_tr,pad_rp;
extern void CheckPadVSyncCallBack(void),CheckPadData(void);
