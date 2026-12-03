typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct {
    u64 loops:15,eop:1,pad:30,pre:1,primitive:11,format:2,registers:4;
    u64 reg0:4,other_regs:60;
} GifTag;
typedef struct {u32 command,address,pad,vif;GifTag tag;u64 registers[16];} MenuPacket;
extern u64 blend_values[4][4];
static inline void init_font_packet(MenuPacket*p,int blend,int primitive,int color){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: no VIF quadword or GIF tag (the text printer's recorder reads the eight pairs after them) */
#else
 *(u128*)&p->tag=(u128){0};
 p->command=0x11000000;p->address=0;p->pad=0;p->vif=0x50000009;
 p->tag.loops=8;p->tag.eop=1;p->tag.registers=1;p->tag.reg0=14;
#endif
 p->registers[0]=0x5000d;p->registers[1]=72;
 p->registers[2]=1;p->registers[3]=69;
 p->registers[4]=primitive;p->registers[5]=21;
 p->registers[6]=blend_values[blend][0]|(blend_values[blend][1]<<2)|(blend_values[blend][2]<<4)|(blend_values[blend][3]<<6)|(128ULL<<32);
 p->registers[7]=67;p->registers[8]=0;p->registers[9]=73;
 p->registers[10]=((u64)color<<32)|0x8080;p->registers[11]=59;
 p->registers[12]=0;p->registers[13]=75;
 p->registers[14]=5;p->registers[15]=9;
}
void KPutsInitSub(MenuPacket*p,int kind){switch(kind){
 case 1:init_font_packet(p,0,97,128);break;
 case 3:init_font_packet(p,1,97,128);break;
 case 4:init_font_packet(p,3,97,128);break;
 case 5:init_font_packet(p,2,1,128);break;
 case 6:init_font_packet(p,2,1,64);break;
 case 0:case 2:case 7:case 8:init_font_packet(p,2,97,128);break;
}}
