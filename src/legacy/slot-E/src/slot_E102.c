typedef unsigned short u16;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { unsigned char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_prefix_10[340];float y;unsigned char pad_position[148];u16 life;unsigned char pad[6];u16 frame,unused,frames,delay,tick; } Sheet;
#else
typedef struct { unsigned char prefix[356];float y;unsigned char pad_position[148];u16 life;unsigned char pad[6];u16 frame,unused,frames,delay,tick; } Sheet;
#endif
extern int g_bEventNow;
extern void UnlinkList(Sheet *);
extern void Setsheet_objST(Sheet *);
void _ControlSheetFireBlow(Sheet *s) {
    if(!g_bEventNow) {UnlinkList(s);return;}
    if(!s->life) {UnlinkList(s);return;}
    Setsheet_objST(s);
    if(s->tick<s->delay)++s->tick;
    else {s->tick=0;s->frame=(u16)(s->frame+1)%s->frames;}
    s->y-=20.0f;
    --s->life;
}
