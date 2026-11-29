#define OC_REGION_ONLY
#include "047_option.h"
typedef unsigned long long u64;
struct Node87{unsigned char pad[8];int index;};
struct Oid87{int pad[7];int u,v,w,h;};
struct Vertex87{unsigned short u,v;unsigned pad0;unsigned short x,y;unsigned z;u64 pad1;};
struct Sprite87{u64 tex,prim,rgba;struct Vertex87 vert[4];};
struct List87{int flags;struct Node87 *head;};
struct Packet87{unsigned char bytes[144];};
struct Option87{unsigned char pad[320];struct Packet87 packet[2][OC_PACKETS];unsigned char gap[OC_OFS(0x38eec + OC_GROW)-320-2*OC_PACKETS*144];struct List87 lists[OC_LISTS];};
extern struct Option87 *ocp;
extern struct Oid87 oid[96];
extern int oped_char2modelno[28];
extern struct{unsigned char pad[0x1e34];int selected[24];}gstatus;
extern u64 OTexGet(int,int);
static __inline__ int ImageU(int i){return oid[i].u;}
static __inline__ int ImageV(int i){return oid[i].v;}
static __inline__ int ImageW(int i){return oid[i].w;}
static __inline__ int ImageH(int i){return oid[i].h;}
static __inline__ void SetUV(struct Sprite87 *sprite,int u,int v,int w,int h){
 int u1=u+w,v1=v+h;
 sprite->vert[0].u=u<<4;sprite->vert[0].v=v<<4;
 sprite->vert[1].u=u1<<4;sprite->vert[1].v=v<<4;
 sprite->vert[2].u=u<<4;sprite->vert[2].v=v1<<4;
 sprite->vert[3].u=u1<<4;sprite->vert[3].v=v1<<4;
}
void OptionOpEdSelKaoPut(int frame)
{
    int slot;
    for (slot = 72; slot < 96; slot++) {
        struct Node87 *node = ocp->lists[slot].head;
        struct Sprite87 *sprite = (struct Sprite87 *)(ocp->packet[frame][node->index].bytes + 32);
        int i, selected;
        sprite->tex = OTexGet(slot, 2);
        selected = gstatus.selected[slot - 72];
        for (i = 0; i < 28; i++)
            if (selected == oped_char2modelno[i])
                break;
        if (i == 28)
            i = 0;
        SetUV(sprite, ImageU(i + 44), ImageV(i + 44), ImageW(i + 44), ImageH(i + 44));
    }
}
