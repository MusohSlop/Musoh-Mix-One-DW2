typedef unsigned char u8;
typedef struct {u8 data[32];} VifPacket;
typedef struct {u8 prefix[336];u8 fonts_a[2][9][144];u8 fonts_b[2][6][144];} FontBlocks;
extern VifPacket gVif1Packet[2];
extern u8 *csel_buff;
extern void kiri_move(void *,void *,int,int),g_SelLR_move(void *,int,int,int);
extern void sceVif1PkRef(void *,void *,int,int,int,int),g_draw_mode_moji_vifgt(void *,void *);
void draw_charsel(void) {
    int i,qwc;
    VifPacket *vif;
    kiri_move((void *)(*(int *)0x70003ffc*3424+(unsigned int)csel_buff+9360),csel_buff+31428,*(int *)(csel_buff+31416),0);
    g_SelLR_move((void *)(*(int *)0x70003ffc*3424+(unsigned int)csel_buff+10144),*(int *)(csel_buff+31376),10,*(int *)(csel_buff+31400));
    vif=&gVif1Packet[*(int *)0x70003ffc];
    sceVif1PkRef(vif,csel_buff+48+*(int *)0x70003ffc*144,9,0,0,0);
    qwc=9;
    for(i=0;i<9;++i)sceVif1PkRef(vif,((FontBlocks *)csel_buff)->fonts_a[*(int *)0x70003ffc][i],qwc,0,0,0);
    for(i=0;i<6;++i)sceVif1PkRef(vif,((FontBlocks *)csel_buff)->fonts_b[*(int *)0x70003ffc][i],qwc,0,0,0);
    g_draw_mode_moji_vifgt(vif,csel_buff+4656+*(int *)0x70003ffc*1440);
    sceVif1PkRef(vif,csel_buff+7536+*(int *)0x70003ffc*3424,214,0,0,0);
    ++*(int *)(csel_buff+31416);
}
