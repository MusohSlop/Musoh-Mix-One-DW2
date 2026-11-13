/* killcnt.c: KCNT_InitCount */
typedef unsigned long long u64;

struct TextureInfo { int x, y, u, v, width, height, palette, other; };
struct Sprite { u64 data[26]; };
struct Packet { char header[16]; struct Sprite sprite[23]; };

extern struct Packet KCntPkt[2];
extern struct TextureInfo KCntTexInfo[23];
extern u64 (*gulClutData)[4], sprt_tex0;
extern int KCntTimer, KCntBackUp, KCntFlushTime, KCntFlushNum;
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, struct TextureInfo *, int);

static inline u64 texture_word(int palette)
{
    return (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[palette + 80][0] >> 6) << 37);
}

void KCNT_InitCount(void)
{
    int i, j;
    struct Packet *p;
    struct Sprite *s;
    struct TextureInfo *t;

    KCntFlushNum = 50;
    KCntTimer = 0;
    KCntBackUp = 0;
    KCntFlushTime = 0;
    for (i = 0; i < 2; i++) {
        p = &KCntPkt[i];
        GSPRM_InitVif1Code(p, 299);
        s = p->sprite;
        t = KCntTexInfo;
        for (j = 0; j < 23; j++) {
            GSPRM_InitSprtPacket(s, texture_word(t->palette), t, 65535);
            if (j >= 3 && j < 19) {
                s->data[6] = 0x8000000044ULL;
            } else if (j >= 19 && j < 23) {
                s->data[6] = 0x8000000048ULL;
            }
            s++;
            t++;
        }
    }
}
