#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's pobj pointer at 0x08 named (general_object_clip2's Gobject) */
typedef struct Gobj{void*prev;struct Gobj*next;void*dw2_pobj;unsigned short id;unsigned char pad2[6];unsigned char x,y,pad3[3],kind,pad4,number;unsigned int flags;}Gobj;
#else
typedef struct Gobj{void*prev;struct Gobj*next;unsigned char pad[4];unsigned short id;unsigned char pad2[6];unsigned char x,y,pad3[3],kind,pad4,number;unsigned int flags;}Gobj;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cobj{unsigned char pad[0]; void *dw2_p0[3];Gobj*link;unsigned char pad2[0]; void *dw2_p10; unsigned char dw2_pad2_14[2];unsigned short flags,id;unsigned char pad3[3];unsigned char kind,subtype,number;}Cobj;
#else
typedef struct Cobj{unsigned char pad[12];Gobj*link;unsigned char pad2[6];unsigned short flags,id;unsigned char pad3[3];unsigned char kind,subtype,number;}Cobj;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Mobj{unsigned char pad[0x40];void *dw2_p40[2];Cobj*owner;void *value1,*value2;unsigned char number,kind;}Mobj;
#else
typedef struct Mobj{unsigned char pad[0x48];Cobj*owner;int value1,value2;unsigned char number,kind;}Mobj;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Bobj{void *pad;Cobj*owner;unsigned char pad2,kind,pad3[2],x,y;}Bobj;
#else
typedef struct Bobj{unsigned int pad;Cobj*owner;unsigned char pad2,kind,pad3[2],x,y;}Bobj;
#endif
extern Gobj*pGobjHead;extern Mobj*NewMobjList(void);extern void InitMobjData(Mobj*);extern Bobj*NewBobjList(int);
void SetCobj2Others(Cobj*c){Gobj*g=pGobjHead;Mobj*m;c->link=0;for(;g;g=g->next){if(g->id==c->id){c->link=g;if(c->kind==1||c->kind==6){m=NewMobjList();m->owner=c;m->value1=m->value2=0;m->number=g->number;m->kind=g->kind;InitMobjData(m);if(c->kind==6)c->flags&=0xfffe;}else if(c->kind==2){Bobj*b;if(!g->number){g->number=100;c->number=100;}b=NewBobjList(g->number);b->owner=c;b->kind=g->kind;b->x=g->x;b->y=g->y;if(g->number!=100){g->flags|=0x20000;c->flags&=0xfffe;}}return;}}if(c->kind==1){m=NewMobjList();m->owner=c;m->value1=m->value2=0;m->number=c->number;m->kind=c->subtype;}}
