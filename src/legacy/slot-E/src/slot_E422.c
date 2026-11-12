typedef unsigned char u8;
typedef struct { u8 pad[31360];int cursor[4];u8 pad2[48];int mode; } Selection;
extern Selection *csel_buff;
extern short cs_ps_cursor[6][4];
extern int gResV_div;
extern void g_ivector_SetInitData(void *,void *,int);
extern void g_ivector_ADD_gScreen(void *);
extern void g_ivector_SLL_4(void *);
extern void g_set_GourXYZ(void *,void *,unsigned int);
void set_ps_cursor(void *packet,int selection) {
    int player;
    g_ivector_SetInitData(csel_buff->cursor,cs_ps_cursor[selection],gResV_div);
    player=0;
    if(csel_buff->mode==1) { if(selection<2) player=0; else player=csel_buff->mode; }
    csel_buff->cursor[0]+=player*160;
    csel_buff->cursor[2]+=player*160;
    g_ivector_ADD_gScreen(csel_buff->cursor);
    g_ivector_SLL_4(csel_buff->cursor);
    g_set_GourXYZ(packet,csel_buff->cursor,0xfff0);
}
