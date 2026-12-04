#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_listobj.h"
/* PC (64-bit): the list node's prev pointer named, the data 16-aligned, each pool's callback where every kind of it
   has it (include/dw2_listobj.h): 0x80 (conts), 0xb68 (vu1 parts), 0x2c0 (event robots) on x86-64 */
typedef struct Cont{unsigned short state;unsigned char p[6];struct Cont*next;void*dw2_prev;DW2_LIST_A10;unsigned char p2[0x54];DW2_LIST_PAD(dw2_p64,0xc);void(*control)(void*,void*);}Cont;
typedef struct Vu{unsigned short state;unsigned char p[6];struct Vu*next;void*dw2_prev;DW2_LIST_A10;unsigned char p2[0xb48];void(*control)(void*,void*);}Vu;
typedef struct Ev{unsigned short state;unsigned char p[6];struct Ev*next;void*dw2_prev;DW2_LIST_A10;unsigned char p2[0x270];DW2_LIST_PAD(dw2_unit,0x40);void(*control)(void*);}Ev;
#else
typedef struct Cont{unsigned short state;unsigned char p[6];struct Cont*next;unsigned char p2[0x58];void(*control)(void*,void*);}Cont;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet{unsigned short state;unsigned char p[6];struct Sheet*next;unsigned char p2[0]; void *dw2_pc; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_p2_10[592];void(*control)(void*,void*);}Sheet;
#else
typedef struct Sheet{unsigned short state;unsigned char p[6];struct Sheet*next;unsigned char p2[0x254];void(*control)(void*,void*);}Sheet;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: Vu and Ev with Cont above */
#else
typedef struct Vu{unsigned short state;unsigned char p[6];struct Vu*next;unsigned char p2[0xb4c];void(*control)(void*,void*);}Vu;
typedef struct Ev{unsigned short state;unsigned char p[6];struct Ev*next;unsigned char p2[0x274];void(*control)(void*);}Ev;
#endif
extern Cont *TopOfEvContObj,*TopOfContObj;extern Sheet *TopOfSheetObj,*TopOfEffectObj,*TopOfEffLightObj;extern Vu*TopOfVu1PartObj;extern Ev*TopOfEvrobObj;extern void UnlinkListReal(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the callers pass the frame parity, an int (the EE passed it in a register); the callbacks get it
   in the pointer-sized argument as before */
void set_List_control(int frame){void*arg=(void*)(__INTPTR_TYPE__)frame;Cont*c;Sheet*s;Vu*v;Ev*e;c=TopOfEvContObj;if(c){if(c->state==3)UnlinkListReal(c);else if(c->control){c->state=1;c->control(c,arg);}}for(s=TopOfSheetObj;s;s=s->next){if(s->state==3)UnlinkListReal(s);else if(s->control){s->state=1;s->control(s,arg);}}for(s=TopOfEffectObj;s;s=s->next){if(s->state==3)UnlinkListReal(s);else if(s->control){s->state=1;s->control(s,arg);}}for(v=TopOfVu1PartObj;v;v=v->next){if(v->state==3)UnlinkListReal(v);else if(v->control){v->state=1;v->control(v,arg);}}for(c=TopOfContObj;c;c=c->next){if(c->state==3)UnlinkListReal(c);else if(c->control){c->state=1;c->control(c,arg);}}for(e=TopOfEvrobObj;e;e=e->next){if(e->state==3)UnlinkListReal(e);else if(e->control){e->state=1;e->control(e);}}for(s=TopOfEffLightObj;s;s=s->next){if(s->state==3)UnlinkListReal(s);else if(s->control){s->state=1;s->control(s,arg);}}}
#else
void set_List_control(void*arg){Cont*c;Sheet*s;Vu*v;Ev*e;c=TopOfEvContObj;if(c){if(c->state==3)UnlinkListReal(c);else if(c->control){c->state=1;c->control(c,arg);}}for(s=TopOfSheetObj;s;s=s->next){if(s->state==3)UnlinkListReal(s);else if(s->control){s->state=1;s->control(s,arg);}}for(s=TopOfEffectObj;s;s=s->next){if(s->state==3)UnlinkListReal(s);else if(s->control){s->state=1;s->control(s,arg);}}for(v=TopOfVu1PartObj;v;v=v->next){if(v->state==3)UnlinkListReal(v);else if(v->control){v->state=1;v->control(v,arg);}}for(c=TopOfContObj;c;c=c->next){if(c->state==3)UnlinkListReal(c);else if(c->control){c->state=1;c->control(c,arg);}}for(e=TopOfEvrobObj;e;e=e->next){if(e->state==3)UnlinkListReal(e);else if(e->control){e->state=1;e->control(e);}}for(s=TopOfEffLightObj;s;s=s->next){if(s->state==3)UnlinkListReal(s);else if(s->control){s->state=1;s->control(s,arg);}}}
#endif
