typedef unsigned long long u64;
typedef struct RGB {unsigned int r,g,b;} RGB;
extern RGB grd_rgb[16];
void KPutsSetRGBAll(u64 *packet,int color){u64 rgba;packet[5]=packet[2]=0x180808080ULL;rgba=(u64)grd_rgb[color].r|((u64)grd_rgb[color].g<<8)|((u64)grd_rgb[color].b<<16)|0x80000000|0x100000000ULL;packet[11]=packet[8]=rgba;}
