/* killcnt.c: KCNT_InitCount */
#include "region.h"
typedef unsigned long long u64;

#if DW2_REGION >= DW2_REGION_US
/* US: the KO counter starts from the player's stage KO count (maindata.player, halfword at 0x30). */
struct KcntUnit { unsigned char pad0[0x30]; unsigned short ko; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
struct KcntMainData { unsigned char pad0[0x3e30]; int dw2_player_off; };     /* the player's unit: DW2_MAIN_UNIT */
#else
struct KcntMainData { unsigned char pad0[0x3e30]; struct KcntUnit *player; };
#endif
extern struct KcntMainData maindata;
#endif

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

#if DW2_REGION >= DW2_REGION_US
    {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        int ko = DW2_MAIN_UNIT(struct KcntUnit, maindata.dw2_player_off)->ko;
#else
        int ko = maindata.player->ko;
#endif

        KCntTimer = 0;
        KCntBackUp = ko < 10000 ? ko : 9999;
        KCntFlushTime = 0;
        KCntFlushNum = (KCntBackUp / 50 + 1) * 50;
    }
#else
    KCntFlushNum = 50;
    KCntTimer = 0;
    KCntBackUp = 0;
    KCntFlushTime = 0;
#endif
    for (i = 0; i < 2; i++) {
        p = &KCntPkt[i];
        GSPRM_InitVif1Code(p, 299);
        for (j = 0; j < 23; j++) {
            s = &p->sprite[j];
            t = &KCntTexInfo[j];
            GSPRM_InitSprtPacket(s, texture_word(t->palette), t, 65535);
            if (j >= 3 && j < 19) {
                s->data[6] = 0x8000000044ULL;
            } else if (j >= 19 && j < 23) {
                s->data[6] = 0x8000000048ULL;
            }
        }
    }
}
