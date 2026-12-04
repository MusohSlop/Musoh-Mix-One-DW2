#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the Mobj (cobj at 0x50, index at 0x68), its Cobject (link at 0x18, rotation at 0x50) and that
   Cobject's Gobject (rotation at 0x40): one view each */
struct Gobj58 {void *dw2_p0[3];unsigned char pad0c[__SIZEOF_POINTER__ == 8 ? 0x28 : 0x24];int state;};
struct Object58 {void *dw2_p0[3];struct Gobj58 *child;unsigned char pad1[__SIZEOF_POINTER__ == 8 ? 0x30 : 0x20];int state;};
struct Mobj58 {unsigned char pad0[0x40];void *dw2_p40[2];struct Object58 *object;void *dw2_link[2];unsigned char index;unsigned char tail[11];};
extern unsigned long long eventTable;
extern int SetMobjRot(struct Mobj58*,int,int,float);
extern void ResetGobjAndCobj(struct Gobj58*,struct Object58*,int);
int SetBridge(struct Mobj58 *p){struct Object58 *obj;struct Gobj58 *child;if(SetMobjRot(p,0,180,-0.007757017854601145f))return 1;obj=p->object;child=obj->child;child->state=0;obj->state=0;ResetGobjAndCobj(child,obj,1);eventTable|=1<<((p->index+10)&31);return 0;}
#else
struct Object58 {unsigned char pad0[12];struct Object58 *child;unsigned char pad1[32];int state;};
struct Mobj58 {unsigned char pad0[0x48];struct Object58 *object;unsigned char pad1[8];unsigned char index;unsigned char tail[11];};
extern unsigned long long eventTable;
extern int SetMobjRot(struct Mobj58*,int,int,float);
extern void ResetGobjAndCobj(struct Object58*,struct Object58*,int);
int SetBridge(struct Mobj58 *p){struct Object58 *obj,*child;if(SetMobjRot(p,0,180,-0.007757017854601145f))return 1;obj=p->object;child=obj->child;child->state=0;obj->state=0;ResetGobjAndCobj(child,obj,1);eventTable|=1<<((p->index+10)&31);return 0;}
#endif
