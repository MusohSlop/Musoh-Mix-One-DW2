#include "077_stgtitle.h"

extern u64 STGTL_BgTex0;
extern u64 STGTL_FontTex0[2];
extern StgTexInfo StgTLBgTexInfo;
extern StgTexInfo StgTLFontTexInfo[2];

typedef struct StgTextureBuffer {
    u64 address;
    int width, height, psm;
    int pad[3];
} StgTextureBuffer;

extern StgTextureBuffer game_gulTexData[50];
extern int g_bSoftReset;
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

int STGTL_Main(int stage)
{
    int i, j, frame;
    int result;

    change_gulbufdata(1);
    STGTL_ReadData(stage);
    for (i = 0; i < 2; i++) {
        StgSprite *sprite = (StgSprite *)&StgTL_Pkt[i];
        GSPRM_InitVif1Code(sprite, 39);
        sprite = (StgSprite *)((char *)sprite + 16);
        GSPRM_InitSprtPacket(sprite, STGTL_BgTex0, &StgTLBgTexInfo, 1);
        sprite->alpha = 0x8000000048ULL;
        sprite++;
        for (j = 0; j < 2; j++, sprite++) {
            GSPRM_InitSprtPacket(sprite, STGTL_FontTex0[j], &StgTLFontTexInfo[j], 65535);
            sprite->alpha = 0x8000000048ULL;
        }

    }
    InitFeedBack(game_gulTexData[3].address >> 11);
    wait_vsync();
    SetClearColor(0, 0, 0);
    for (i = 0; i < 6; i++) {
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
        if ((pad_tr & 0x4008) || frame >= 352) {
            result = 1;
            break;
        }
        STGTL_MoveDraw(frame);
        frame++;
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
