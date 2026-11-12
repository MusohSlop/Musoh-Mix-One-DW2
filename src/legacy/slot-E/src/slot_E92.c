typedef unsigned long long u64;
extern int briefing_blink_counter;
extern int g_get_blink(int,int);
void g_set_briefing_back(void *packet) {
    u64 *quad=(u64 *)((unsigned char *)packet+32);
    int phase=briefing_blink_counter>>3;
    quad[1]=((u64)(g_get_blink(phase,64)+16)<<16)|0x180000000ULL;
    quad[3]=((u64)(g_get_blink(phase+32,64)+16)<<16)|0x180000000ULL;
    quad[5]=((u64)(g_get_blink(phase+64,64)+16)<<16)|0x180000000ULL;
    quad[7]=((u64)(g_get_blink(phase+96,64)+16)<<16)|0x180000000ULL;
    ++briefing_blink_counter;
}
