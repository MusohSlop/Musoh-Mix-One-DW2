#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
struct Snow52 {unsigned char pad0[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad010[0x1e6];unsigned short alpha;unsigned char pad1[0x5c];float nearRange,farRange;};
#else
struct Snow52 {unsigned char pad0[0x1f6];unsigned short alpha;unsigned char pad1[0x5c];float nearRange,farRange;};
#endif
extern void set_sight_stage_range(float,float);
void _UpDateSnowEnv(struct Snow52 *p,float intensity){p->alpha=(unsigned char)(unsigned int)(intensity*48.0f);set_sight_stage_range(p->nearRange-(p->nearRange-1500.0f)*intensity,p->farRange-(p->farRange-3000.0f)*intensity);}
