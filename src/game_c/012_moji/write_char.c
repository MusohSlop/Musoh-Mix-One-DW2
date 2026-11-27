#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define MOJI_Y_BASE 1928 /* EU: PAL 512-line screen top (2048 - 120) */
#else
#define MOJI_Y_BASE 1948
#endif
typedef struct MojiSprite {
    unsigned char pad0[0x18];
    short u0, v0;
    unsigned char pad1c[4];
    short x0, y0;
    int z0;
    short u1, v1;
    unsigned char pad2c[4];
    short x1, y1;
    int z1;
} MojiSprite;

extern int Sp_cnt, Now_x, Now_y;
extern unsigned long long *Cbp;
extern int Wides[];

static __inline__ int get_char_index(int c,int punctuation){
 int chars[11]={'\'', '"', '#', ':', '%', '/', '.', ',', '!', '?', '-'};
 unsigned result;
 if(((unsigned)c-'0')<10)result=c-'0';
 else if(((unsigned)c-'a')<26)result=c-'a'+11;
 else if(((unsigned)c-'A')<26)result=c-'A'+11;
 else {result=10;if(punctuation){
  for(result=0;result<11;result++)if(chars[result]==c)break;
  if(result==11)result=10;else result+=37;
 }}
 return result;
}


static __inline__ void sprite_position(MojiSprite *s,int x,int y,int width,int height,int z)
{
 s->x0=x<<4;s->y0=y<<4;s->z0=z;
 s->x1=(x+width)<<4;s->y1=(y+height)<<4;s->z1=z;
}
static __inline__ void sprite_uv(MojiSprite *s,int u,int v,int width,int height)
{
 s->u0=u<<4;s->v0=v<<4;
 s->u1=(u+width)<<4;s->v1=(v+height)<<4;
}

void write_char(int c, int font)
{
    int ofs[3][2] = {{0, 0}, {0, 0}, {0x200, 0xa0}};
    int div[3] = {0x100, 0x100, 0x100};

    if (c == 10) {
        Now_y += Wides[font] / 2;
        Now_x = 0;
        return;
    }
    if (Sp_cnt < 200) {
        MojiSprite *s = (MojiSprite *)((unsigned char *)Cbp + (Sp_cnt * 64 + 16));
        int x;

        c = get_char_index(c, font);
        x = Now_x;
        if (c == 10) {
            int w = Wides[font];
            Now_x = x + w;
            if (640 - Wides[0] < Now_x) {
                Now_x = 0;
                Now_y += w / 2;
            }
        } else {
            int w = Wides[font];
            int y = Now_y;
            int a = x + 1744;
            int b = y + MOJI_Y_BASE;
            s->x0 = a << 4; s->y0 = b << 4; s->z0 = 0xffff;
            s->x1 = (a + w) << 4; s->y1 = (b + w / 2) << 4; s->z1 = 0xffff;
            a = c * w;
            b = a / div[font] * w;
            a = a % div[font] + ofs[font][0];
            b += ofs[font][1];
            Sp_cnt++;
            Now_x = x + Wides[font];
            sprite_uv(s,a,b,w,w);
            if (640 - Wides[0] < Now_x) {
                Now_x = 0;
                Now_y = y + Wides[font] / 2;
            }
        }
    }
}
