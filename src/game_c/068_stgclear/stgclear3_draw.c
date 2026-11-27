typedef unsigned char u8;
typedef struct { u8 data[32]; } VifPacket;
extern VifPacket gVif1Packet[2];
extern u8 *cl3buf;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
extern void g_draw_briefing_back(void *,void *);
extern void g_draw_mode_moji_vifgt(void *,void *);
void stgclear3_draw(void) {
    int *index=(int *)0x70003ffc;
    VifPacket *packet=&gVif1Packet[*index];
    sceVif1PkRef(packet,cl3buf+2880+*index*144,9,0,0,0);
    g_draw_briefing_back(packet,cl3buf+3552+*index*112);
    sceVif1PkRef(packet,cl3buf+3168+*index*192,12,0,0,0);
    g_draw_mode_moji_vifgt(packet,cl3buf+*index*1440);
}
