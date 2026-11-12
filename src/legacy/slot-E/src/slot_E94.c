typedef struct { unsigned char bytes[144]; } FontPacket;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
void g_draw_mode_moji_vifgt(void *vif,FontPacket *packets) {
    int i;
    for(i=0;i<10;++i) sceVif1PkRef(vif,&packets[i],9,0,0,0);
}
