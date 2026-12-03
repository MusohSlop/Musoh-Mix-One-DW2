typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;
typedef union {u16 phase;u8 bytes[2];} ColorPhase;
extern ColorPhase color_phase[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the 28 select units are 0x290 bytes each on x86-64 (054_charsel.h's CselObj) */
typedef struct {u8 pad[31388 + (__SIZEOF_POINTER__ == 8 ? 28 * 0x40 : 0)];u8 color[4];} SelectBuffer;
#else
typedef struct {u8 pad[31388];u8 color[4];} SelectBuffer;
#endif
extern SelectBuffer *csel_buff;
void cs_set_rgb0(u64 *packet) {
    int i;
    for(i=0;i<4;++i) {
        color_phase[i].phase+=2;
        if(color_phase[i].phase&256)csel_buff->color[i]=255-color_phase[i].bytes[0];
        else csel_buff->color[i]=color_phase[i].bytes[0];
    }
    packet[1]=((u64)csel_buff->color[0]<<16)|0x140000000ULL;
    packet[3]=((u64)csel_buff->color[1]<<16)|0x140000000ULL;
    packet[5]=((u64)csel_buff->color[2]<<16)|0x140000000ULL;
    packet[7]=((u64)csel_buff->color[3]<<16)|0x140000000ULL;
}
