typedef unsigned long long u64;
typedef unsigned char u8;
extern void __builtin_delete(void *);
typedef struct {void *pointers[4096];int count;} PointerArray;
#define DESTROY_ARRAY(name) void name(PointerArray*self,int flags){int count=self->count;void **p;if(count>0){int n=count;p=self->pointers;do{*p=0;p++;}while(--n);}self->count=0;if(flags&1)__builtin_delete(self);}
extern void MakeViewMatrix__7CCamera(void *);
typedef struct {float value[4];} Vector __attribute__((aligned(16)));
typedef struct {Vector position,target;u8 padding[0x180];float value;} Camera;
void SetCamera__7CCameraR7CVectorT1f(Camera*self,Vector *position,Vector *target,float value){self->position=*position;self->target=*target;self->value=value;MakeViewMatrix__7CCamera(self);}
