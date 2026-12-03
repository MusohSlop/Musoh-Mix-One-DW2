typedef unsigned char u8;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the game object's pobj pointer at 0x08 named (general_object_clip2's Gobject) */
typedef struct GObject { void *prev;struct GObject *next;void *dw2_pobj;u8 pad[15];u8 group; } GObject;
#else
typedef struct GObject { void *prev;struct GObject *next;u8 pad[19];u8 group; } GObject;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { u8 pad[928];GObject *ships[20];u8 tail[12]; void *dw2_p3fc[2]; u8 dw2_tail_404[4]; void *dw2_p408; u8 dw2_tail_40c[4]; void *dw2_p410; u8 dw2_tail_414[52]; void *dw2_p448[2]; u8 dw2_tail_450[4]; void *dw2_p454; u8 dw2_tail_458[4]; void *dw2_p45c; u8 dw2_tail_460[52]; void *dw2_p494[2]; u8 dw2_tail_49c[4]; void *dw2_p4a0; u8 dw2_tail_4a4[4]; void *dw2_p4a8; u8 dw2_tail_4ac[52]; void *dw2_p4e0[2]; u8 dw2_tail_4e8[4]; void *dw2_p4ec; u8 dw2_tail_4f0[4]; void *dw2_p4f4; u8 dw2_tail_4f8[52]; void *dw2_p52c[2]; u8 dw2_tail_534[4]; void *dw2_p538; u8 dw2_tail_53c[4]; void *dw2_p540; u8 dw2_tail_544[52]; void *dw2_p578[2]; u8 dw2_tail_580[4]; void *dw2_p584; u8 dw2_tail_588[4]; void *dw2_p58c; u8 dw2_tail_590[52]; void *dw2_p5c4[2]; u8 dw2_tail_5cc[4]; void *dw2_p5d0; u8 dw2_tail_5d4[4]; void *dw2_p5d8; u8 dw2_tail_5dc[216]; void *dw2_p6b4; u8 dw2_tail_6b8[64]; void *dw2_p6f8[54]; void *dw2_p7d0; u8 dw2_tail_7d4[44]; } EventState;
#else
typedef struct { u8 pad[928];GObject *ships[20];u8 tail[1040]; } EventState;
#endif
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
