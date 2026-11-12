typedef struct {unsigned short flags;} Vertex;
typedef struct {unsigned int count;Vertex*items[1];} Table;
extern Table*Stg_vanip;
extern void anim_move_vertex_main(Vertex*,int);
void anim_move_vertex(int mode){if(Stg_vanip){unsigned int i,count=Stg_vanip->count;Vertex**item=Stg_vanip->items;for(i=0;i<count;i++,item++){Vertex*p=*item;if(p->flags&0x8000){anim_move_vertex_main(p,mode);p->flags&=0x7fff;}}}}
