typedef unsigned char u8;
typedef struct GObject { void *prev;struct GObject *next;u8 pad[19];u8 group; } GObject;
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
