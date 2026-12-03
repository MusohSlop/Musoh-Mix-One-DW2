typedef unsigned short u16;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { unsigned char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_prefix_10[492];u16 life;unsigned char pad[6];u16 frame,unused,frames,delay,tick; } Sheet;
#else
typedef struct { unsigned char prefix[508];u16 life;unsigned char pad[6];u16 frame,unused,frames,delay,tick; } Sheet;
#endif
extern int _bUnlinkPillar;
extern void UnlinkList(Sheet *);
extern void Setsheet_objST(Sheet *);
void _ControlSheetFirePillar(Sheet *s) {
    if(_bUnlinkPillar) {UnlinkList(s);return;}
    Setsheet_objST(s);
    if(s->tick<s->delay)++s->tick;
    else {s->tick=0;s->frame=(u16)(s->frame+1)%s->frames;}
    --s->life;
}
