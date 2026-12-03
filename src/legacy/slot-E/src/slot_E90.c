typedef unsigned char u8;
typedef struct Link { void *prev;struct Link *next; } Link;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's pobj pointer at 0x08 named (general_object_clip2's Gobject) */
typedef struct { Link link;void *dw2_pobj;u8 pad[15];u8 group;unsigned int flags; } GObject;
#else
typedef struct { Link link;u8 pad[19];u8 group;unsigned int flags; } GObject;
#endif
typedef struct { Link link;u8 pad[14];unsigned short flags;u8 pad2[7];u8 group; } CObject;
extern Link *pGobjHead;
extern Link *pCobjHead;
void g_EventShowObject(int group,int visible,int special) {
    Link *node=pGobjHead;
    Link *head=pCobjHead;
    for(;node;node=node->next) {
        GObject *g=(GObject *)node;
        if(group!=g->group)continue;
        if(visible) g->flags&=~0x20000;
        else g->flags|=0x20000;
        if(special) g->flags|=0x40000;
        else g->flags&=~0x40000;
    }
    for(node=head;node;node=node->next) {
        CObject *c=(CObject *)node;
        if(group!=c->group)continue;
        if(visible)c->flags|=1;
        else c->flags&=~1;
    }
}
