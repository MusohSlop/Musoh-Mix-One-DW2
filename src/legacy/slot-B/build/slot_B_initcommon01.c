typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20, the callbacks at 0xb68/0xb70 on x86-64 */
typedef struct Part{unsigned char p[8];void*dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_p10[0x980];float color[4][4];unsigned char p2[0x128];float size,speed,life;unsigned char p3[0x48];float floor;unsigned char p4[8];void(*control)(void*,int);void(*draw)(void*,int);}Part;
#else
typedef struct Part{unsigned char p[0x990];float color[4][4];unsigned char p2[0x128];float size,speed,life;unsigned char p3[0x48];float floor;unsigned char p4[8];void(*control)(void*,int);void(*draw)(void*,int);}Part;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern Part*getList(int);extern void set_vu1_part_obj(Part*,void*,U64,int,int),set_vu1_part_data(Part*,void*,float,float),common_vu1_part_cont(void*,int),draw_vu1_part(void*,int);extern float get_height2(void*,float*,void*,int);
#else
extern Part*getList(int);extern void set_vu1_part_obj(Part*,void*,U64,int,int),set_vu1_part_data(Part*,void*,float,float),common_vu1_part_cont(void*,int),draw_vu1_part(void*,int);extern float get_height2(void*,float*,int,int);
#endif
void init_common_vu1_part(void*obj,void*data,U64 color,unsigned short kind,float size,float speed){float pos[4];Part*p=getList(3);if(p){set_vu1_part_obj(p,obj,color,255,kind);p->size=size;p->speed=speed;p->life=1.0f/speed;p->color[0][0]=0.001953125f;p->color[0][1]=0.001953125f;p->color[0][2]=1.0f;p->color[0][3]=0.0f;p->color[1][0]=0.001953125f;p->color[1][1]=0.123046875f;p->color[1][2]=1.0f;p->color[1][3]=0.0f;p->color[2][0]=0.123046875f;p->color[2][1]=0.001953125f;p->color[2][2]=1.0f;p->color[2][3]=0.0f;p->color[3][0]=0.123046875f;p->color[3][1]=0.123046875f;p->color[3][2]=1.0f;p->color[3][3]=0.0f;p->floor=get_height2(obj,pos,0,0);p->control=common_vu1_part_cont;p->draw=draw_vu1_part;set_vu1_part_data(p,data,1.1f,15.0f);}}
