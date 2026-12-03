#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): its list node's pointers named, its data 16-aligned at
   0x20, its callback at 0x80 on x86-64 */
struct SmokeObject { unsigned char pad0[0x8]; void *dw2_next, *dw2_prev; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned short timer; unsigned char pad1[0x52]; char dw2_pad64[__SIZEOF_POINTER__ == 8 ? 12 : 0]; void (*update)(struct SmokeObject *); };
#else
struct SmokeObject { unsigned char pad0[0x10]; unsigned short timer; unsigned char pad1[0x52]; void (*update)(struct SmokeObject *); };
#endif
extern struct SmokeObject *getList(int);
extern void SetEvSandSmoke0(struct SmokeObject *);
extern void SetEvSandSmoke1(struct SmokeObject *);
void g_InitEvSandSmoke0(void){
 struct SmokeObject *object=getList(4);
 if(object){object->timer=0;object->update=SetEvSandSmoke0;}
}
void g_InitEvSandSmoke1(void){
 struct SmokeObject *object=getList(4);
 if(object){object->timer=0;object->update=SetEvSandSmoke1;}
}
