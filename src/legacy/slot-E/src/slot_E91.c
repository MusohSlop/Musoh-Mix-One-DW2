typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's pobj pointer at 0x08 named (general_object_clip2's Gobject) */
typedef struct GObject { void *prev;struct GObject *next;void *dw2_pobj;u8 pad[15];u8 group; } GObject;
#else
typedef struct GObject { void *prev;struct GObject *next;u8 pad[19];u8 group; } GObject;
#endif
typedef struct { u8 pad[928];GObject *ships[20];u8 tail[1040]; } EventState;
extern EventState _sMotEveData;
extern GObject *pGobjHead;
extern void set_fire_ship(int,int);
void g_EventFireShip(int group,int state) {
    GObject *g;
    int i;
    for(g=pGobjHead;g;g=g->next) {
        if(group!=g->group)continue;
        for(i=0;i<20;++i)if(g==_sMotEveData.ships[i])break;
        if(i<20)set_fire_ship(i,state);
    }
}
