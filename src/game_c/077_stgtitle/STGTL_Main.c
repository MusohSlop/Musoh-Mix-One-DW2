#include "mods.h"   /* the PC build's Modifications: MOD_ON and the rest are the game as it is on the PS2 */
#include "069_setprim.h"
#include "region.h"

typedef u_long64 u64;

typedef struct StgTitleSprite {
    GsprmSprtPacket gs;
    u64 pad;
} StgTitleSprite;

typedef struct StgTitlePacket {
    unsigned int vif[4];
    StgTitleSprite background, font[2];
} StgTitlePacket;

extern StgTitlePacket StgTL_Pkt[2];
extern volatile u64 pad_tr;
extern void GSPRM_InitVif1Code(unsigned int *, unsigned int);
extern void GSPRM_InitSprtPacket(GsprmSprtPacket *, u64, GsprmTexInfo *, int);
extern u64 STGTL_BgTex0;
extern u64 STGTL_FontTex0[2];
extern GsprmTexInfo StgTLBgTexInfo;
extern GsprmTexInfo StgTLFontTexInfo[2];

typedef struct StgTextureBuffer {
    u64 address;
    int width, height, psm;
    int pad[3];
} StgTextureBuffer;

extern StgTextureBuffer game_gulTexData[50];
/* CheckPadData sets this flag from the VBlank callback. */
extern volatile int g_bSoftReset;
extern void change_gulbufdata(int);
extern void STGTL_ReadData(int);
extern void STGTL_MoveDraw(int);
extern void InitFeedBack(u64);
extern void SetFeedBack(int, int);
extern void StopFeedBack(void);
extern void SetClearColor(int, int, int);
extern int wait_vsync(void);
extern void kSndWrapFlush(int);
extern void msSeOn(unsigned int, unsigned int, unsigned char, unsigned char, unsigned char);
extern void msSeAllOff(void);

enum {
    PAD_START = 0x0008,
#if DW2_REGION >= DW2_REGION_US
    PAD_CROSS = 0x2000, /* the US skips on Circle */
#else
    PAD_CROSS = 0x4000,
#endif
    TITLE_FEEDBACK_WARMUP = 6,
#if DW2_PAL
    TITLE_FRAME_LIMIT = 304 /* Europe: 50 Hz title timing */
#else
    TITLE_FRAME_LIMIT = 352
#endif
};

int STGTL_Main(int stage)
{
    int i, j, frame;
    int result;
    u64 *tex0;
    GsprmTexInfo *info0;

    i = 0;
    change_gulbufdata(1);
    STGTL_ReadData(stage);
    tex0 = STGTL_FontTex0;
    info0 = StgTLFontTexInfo;
    do {
        StgTitlePacket *packet = &StgTL_Pkt[i];
        StgTitleSprite *background, *sprite;
        int next = i + 1;
        u64 *tex = tex0;
        GsprmTexInfo *info = info0;

        GSPRM_InitVif1Code(packet->vif, sizeof(*packet) / sizeof(packet->vif) - 1);
        background = &packet->background;
        sprite = packet->font;
        GSPRM_InitSprtPacket(&background->gs, STGTL_BgTex0, &StgTLBgTexInfo, 1);
        background->gs.env.alpha.data = 0x8000000048ULL;
        for (j = 0; j < 2; tex++, info++, j++, sprite++) {
            GSPRM_InitSprtPacket(&sprite->gs, *tex, info, 65535);
            sprite->gs.env.alpha.data = 0x8000000048ULL;
        }
        i = next;
    } while (i < 2);
    InitFeedBack(game_gulTexData[3].address >> 11);
    wait_vsync();
    SetClearColor(0, 0, 0);
    for (frame = 0; frame < TITLE_FEEDBACK_WARMUP; frame++) {
        SetFeedBack(0, 0);
        wait_vsync();
    }
    result = 0;
    frame = 0;
    msSeOn(1, 0, 112, 64, 60);
    for (;;) {
        kSndWrapFlush(0);
        if (g_bSoftReset)
            break;
        if ((pad_tr & (PAD_START | PAD_CROSS)) || frame >= TITLE_FRAME_LIMIT) {
            result = 1;
            break;
        }
        STGTL_MoveDraw(frame);
        frame++;
        if (!MOD_ON(INTRO_BLUR_FIX))    /* FIX STAGE INTRO EFFECT (0x2c8668): no feedback blur */
            SetFeedBack(1, 232);
        wait_vsync();
    }
    wait_vsync();
    StopFeedBack();
    SetClearColor(0, 0, 0);
    wait_vsync();
    wait_vsync();
    msSeAllOff();
    return result;
}
