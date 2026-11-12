typedef unsigned char u8;
extern u8 *unit_group;
extern u8 maindata[];
typedef struct Obj {int prefix;struct Obj *next;u8 pad[19];u8 id;unsigned int flags;} Obj;
typedef struct Vertex {u8 prefix[12];Obj*object;u8 pad[12];float rate,unused,x,y,z;} Vertex;
typedef struct {int count;Vertex *items[1];} VertexList;
extern VertexList*Stg_vanip;
extern Obj*pGobjHead;
extern Vertex*pEvent_flags;
extern u8 *Stg_tanip,*Stg_free_objp;
void vertex_param_set(int id,float x,float y,float z,float rate){VertexList*list=Stg_vanip;if(list){int n=list->count,i;Vertex**next=list->items;for(i=0;i<n;i++,next++){Vertex*p=*next;if(p->object->id==id){p->rate=rate;p->z=z;p->y=y;p->x=x;}}}}
