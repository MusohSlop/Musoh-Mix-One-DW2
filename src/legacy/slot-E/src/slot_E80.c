typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned char u8;
extern u64 Stg_tex0_buff[90];
void init_object_packet(u32 *object,int count,u64 *textures) {
    int i,j;
    if(!textures) textures=Stg_tex0_buff;
    for(i=0;i<count;++i) {
        int size=object[0];
        int packets=object[8];
        u32 *packet=object+12;
        for(j=0;j<packets;++j) {
            int packet_size=packet[2];
            if(packet[1]==1) *(u64 *)(packet+12)=textures[packet[12]];
            packet=(u32 *)((u8 *)packet+(packet_size<<4));
        }
        object=(u32 *)((u8 *)object+(size<<4)+16);
    }
}
