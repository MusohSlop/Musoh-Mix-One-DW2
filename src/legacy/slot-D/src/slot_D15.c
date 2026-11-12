struct SmokeObject { unsigned char pad0[0x10]; unsigned short timer; unsigned char pad1[0x52]; void (*update)(struct SmokeObject *); };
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
