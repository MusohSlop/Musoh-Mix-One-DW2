typedef signed int s32;
typedef unsigned char u8;
#define DIRECTION(name,shift,mask) s32 name(const void *self) { s32 prior=*(const s32 *)((const u8 *)self+0x108);if(prior==-1)return (*(const s32 *)((const u8 *)self+0x120)>>shift)&1;if(*(const s32 *)((const u8 *)self+0x118)==1)return (*(const s32 *)((const u8 *)self+0x120)>>shift)&1;return (*(const s32 *)((const u8 *)self+0x120)&mask) && *(const s32 *)((const u8 *)self+0x118)>=prior; }
DIRECTION(IsPushUp__6CKzPad,12,0x1000)
DIRECTION(IsPushLeft__6CKzPad,15,0x8000)
DIRECTION(IsPushDown__6CKzPad,14,0x4000)
DIRECTION(IsPushRight__6CKzPad,13,0x2000)
