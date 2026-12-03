#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an effect-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct Sun {unsigned char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x1a8];float angle;unsigned char pad2[0x40];unsigned short age;} Sun;
#else
typedef struct Sun {unsigned char pad[0x1b8];float angle;unsigned char pad2[0x40];unsigned short age;} Sun;
#endif
extern void UnlinkList(void*);
extern void GetViewRot(float*);
extern float normalize_ang(float);
void set_sun(Sun*s){if(s->age>=2)UnlinkList(s);else{float rot[4];s->age++;GetViewRot(rot);s->angle=normalize_ang(rot[0]+rot[0]);}}
