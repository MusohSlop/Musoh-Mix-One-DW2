typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20, the callbacks at 0xb68/0xb70 on x86-64 */
typedef struct Part{unsigned char p[8];void*dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_p10[0x980];float color[4][4];unsigned char p2[0x128];float size,speed,life;unsigned char p3[0x54];void(*control)(void*,int);void(*draw)(void*,int);}Part;
#else
typedef struct Part{unsigned char p[0x990];float color[4][4];unsigned char p2[0x128];float size,speed,life;unsigned char p3[0x54];void(*control)(void*,int);void(*draw)(void*,int);}Part;
#endif
extern U64 PART_RED;extern Part*getList(int);extern void set_vu1_part_obj(Part*,void*,U64,int,int),set_vu1_part_data(Part*,void*,float,float),hit_vu1_part_cont(void*,int),draw_vu1_part(void*,int);
void init_hit_vu1_part(void*obj,void*data){Part*p=getList(3);if(p){set_vu1_part_obj(p,obj,PART_RED,128,4);p->color[0][0]=0.001953125f;p->color[0][1]=0.001953125f;p->color[0][2]=1.0f;p->color[0][3]=0.0f;p->color[1][0]=0.001953125f;p->color[1][1]=0.123046875f;p->color[1][2]=1.0f;p->color[1][3]=0.0f;p->size=1.5f;p->speed=0.18f;p->life=5.55555534362793f;p->color[2][0]=0.123046875f;p->color[2][1]=0.001953125f;p->color[2][2]=1.0f;p->color[2][3]=0.0f;p->color[3][0]=0.123046875f;p->color[3][1]=0.123046875f;p->color[3][2]=1.0f;p->color[3][3]=0.0f;p->control=hit_vu1_part_cont;p->draw=draw_vu1_part;set_vu1_part_data(p,data,0.3f,30.0f);}}
