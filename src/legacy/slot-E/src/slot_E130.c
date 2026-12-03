typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned char u8;
extern u64 Stg_tex0_buff[90];
static inline void relocate_object_packets(u32 *object,int count,u64 *textures) {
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

static inline void initialize_model(u32 *data,u64 *textures) {
    int count=data[0],i;
    u32 *entry=data+1;
    for(i=0;i<count;++i,entry+=2) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC (64-bit): the entry keeps its object's offset from the list (include/020_stage.h) */
        u32 *object=(u32 *)((u8 *)data+(int)entry[0]);
        u32 flags=entry[1];
#else
        u32 *object=(u32 *)(entry[0]+(u32)data);
        u32 flags=entry[1];
        entry[0]=(u32)object;
#endif
        if(!(flags&0x30000000) && (flags&255))relocate_object_packets(object,flags&255,textures);
    }
}

void init_all_free_object_data(u32 *data,u64 *textures) {
    int count=data[0],i;
    u32 *entry=data+1;
    for(i=0;i<count;++i,++entry) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC (64-bit): the table keeps each list's offset from itself (include/020_stage.h) */
        initialize_model((u32 *)((u8 *)data+(int)*entry),textures);
#else
        *entry+=(u32)data;
        initialize_model((u32 *)*entry,textures);
#endif
    }
}
