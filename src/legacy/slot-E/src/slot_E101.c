typedef unsigned short u16;
typedef struct { unsigned char prefix[508];u16 life;unsigned char pad[6];u16 frame,unused,frames,delay,tick; } Sheet;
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
