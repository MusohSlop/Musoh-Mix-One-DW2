typedef struct {unsigned tag,address,pad,vif;} DmaHeader;
extern void FlushCache(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: no data cache to write back, and no VIF quadword (the packets' recorders read the words after it) */
void g_set_vifcode4(DmaHeader*packet,unsigned bytes){(void)packet;(void)bytes;}
#else
static inline void init_vif(DmaHeader*packet,unsigned count){packet->tag=0x11000000;packet->vif=count|0x50000000;packet->address=0;packet->pad=0;}
void g_set_vifcode4(DmaHeader*packet,unsigned bytes){FlushCache(0);init_vif(packet,(bytes>>4)-1);}
#endif
