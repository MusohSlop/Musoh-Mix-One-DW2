typedef unsigned long long u64;
struct Node87{unsigned char pad[8];int index;};
struct Oid87{int pad[7];int u,v,w,h;};
struct Vertex87{unsigned short u,v;unsigned pad0;unsigned short x,y;unsigned z;u64 pad1;};
struct Sprite87{u64 tex,prim,rgba;struct Vertex87 vert[4];};
extern unsigned char *ocp;
extern struct Oid87 oid[96];
extern int oped_char2modelno[28],gstatus[2024];
extern u64 OTexGet(int,int);
void OptionOpEdSelKaoPut(int frame){int slot;for(slot=72;slot<96;slot++){struct Node87 *node=*(struct Node87**)(ocp+0x38ef0+slot*8);struct Sprite87 *sprite=(struct Sprite87*)(ocp+frame*0x1a820+0x140+node->index*144+32);int i=0,selected;struct Oid87 *info;int u,v,u1,v1;sprite->tex=OTexGet(slot,2);selected=gstatus[0x1e34/4+slot-72];while(oped_char2modelno[i]!=selected){i++;if(i>=28)break;}if(i==28)i=0;info=&oid[i+44];u=info->u;v=info->v;u1=u+info->w;v1=v+info->h;sprite->vert[0].u=u<<4;sprite->vert[0].v=v<<4;sprite->vert[1].u=u1<<4;sprite->vert[1].v=v<<4;sprite->vert[2].u=u<<4;sprite->vert[2].v=v1<<4;sprite->vert[3].u=u1<<4;sprite->vert[3].v=v1<<4;}}
